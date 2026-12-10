#include "MainWindow.h"
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(ControladorTramites* controlador, QWidget* parent)
    : QMainWindow(parent), controlador_(controlador) {
    setWindowTitle("SGTE-UNSA - Gestion de Tramites y Expedientes (v1.0.0)");
    resize(1040, 640);
    construirInterfaz();

    connect(controlador_, &ControladorTramites::tramitesActualizados,
            this, &MainWindow::refrescarTabla);
    connect(controlador_, &ControladorTramites::errorOcurrido,
            this, &MainWindow::onErrorControlador);
    connect(btnRegistrar_, &QPushButton::clicked,
            this, &MainWindow::onRegistrarClicked);
    connect(btnAvanzarEstado_, &QPushButton::clicked,
            this, &MainWindow::onAvanzarEstadoClicked);
    connect(btnEliminar_, &QPushButton::clicked,
            this, &MainWindow::onEliminarClicked);
    connect(btnOrdenar_, &QPushButton::clicked,
            this, &MainWindow::onOrdenarClicked);
    connect(btnAuditar_, &QPushButton::clicked,
            this, &MainWindow::onAuditarClicked);
    connect(txtBusqueda_, &QLineEdit::textChanged,
            this, &MainWindow::refrescarTabla);
    connect(cbFiltroEstado_, &QComboBox::currentTextChanged,
            this, &MainWindow::refrescarTabla);

    txtCodigo_->setText(controlador_->generarSiguienteCodigo());
    refrescarTabla();
}

MainWindow::~MainWindow() {
    if (hiloAuditoria_ && hiloAuditoria_->isRunning()) {
        hiloAuditoria_->requestInterruption();
        hiloAuditoria_->wait();
    }
}

void MainWindow::construirInterfaz() {
    auto* central = new QWidget(this);
    auto* layoutPrincipal = new QVBoxLayout(central);

    auto* barraKpi = new QHBoxLayout();
    lblTotal_ = new QLabel("Total: 0", central);
    lblPendientes_ = new QLabel("Pendientes: 0", central);
    lblUrgentes_ = new QLabel("Urgentes: 0", central);
    lblRecaudacion_ = new QLabel("Recaudacion: S/ 0.00", central);
    barraKpi->addWidget(lblTotal_);
    barraKpi->addWidget(lblPendientes_);
    barraKpi->addWidget(lblUrgentes_);
    barraKpi->addWidget(lblRecaudacion_);
    barraKpi->addStretch(1);

    auto* grupoRegistro = new QGroupBox("Nuevo Expediente Academico", central);
    auto* form = new QFormLayout(grupoRegistro);

    txtCodigo_ = new QLineEdit(grupoRegistro);
    txtCodigo_->setReadOnly(true);
    cbTipo_ = new QComboBox(grupoRegistro);
    cbTipo_->addItems({"Matricula", "Carta Practicas", "Grado Bachiller"});
    txtDni_ = new QLineEdit(grupoRegistro);
    txtDni_->setPlaceholderText("8 digitos numericos");
    txtNombre_ = new QLineEdit(grupoRegistro);
    txtNombre_->setPlaceholderText("Apellidos y nombres del estudiante");
    cbModalidad_ = new QComboBox(grupoRegistro);
    cbModalidad_->addItems({"Regular", "Beca 50%", "Exonerado"});
    chkUrgente_ = new QCheckBox("Atencion Urgente (+ S/ 20.00, Prioridad 0)", grupoRegistro);
    btnRegistrar_ = new QPushButton("Registrar Expediente", grupoRegistro);

    form->addRow("Codigo:", txtCodigo_);
    form->addRow("Tipo de tramite:", cbTipo_);
    form->addRow("DNI:", txtDni_);
    form->addRow("Estudiante:", txtNombre_);
    form->addRow("Modalidad de tasa:", cbModalidad_);
    form->addRow("Prioridad:", chkUrgente_);
    form->addRow("", btnRegistrar_);

    auto* barraFiltros = new QHBoxLayout();
    txtBusqueda_ = new QLineEdit(central);
    txtBusqueda_->setPlaceholderText("Buscar por codigo, DNI, estudiante o tipo...");
    cbFiltroEstado_ = new QComboBox(central);
    cbFiltroEstado_->addItems({"Todos", "Pendiente", "En Revision", "Atendido"});
    btnOrdenar_ = new QPushButton("Ordenar por Prioridad", central);
    btnAvanzarEstado_ = new QPushButton("Avanzar Estado", central);
    btnEliminar_ = new QPushButton("Eliminar Seleccionado", central);
    barraFiltros->addWidget(txtBusqueda_, 1);
    barraFiltros->addWidget(cbFiltroEstado_);
    barraFiltros->addWidget(btnOrdenar_);
    barraFiltros->addWidget(btnAvanzarEstado_);
    barraFiltros->addWidget(btnEliminar_);

    tabla_ = new QTableWidget(0, 7, central);
    tabla_->setHorizontalHeaderLabels(
        {"Codigo", "Tipo", "DNI", "Estudiante", "Modalidad", "Costo (S/)", "Estado"});
    tabla_->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tabla_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tabla_->setSelectionBehavior(QAbstractItemView::SelectRows);
    tabla_->setSelectionMode(QAbstractItemView::SingleSelection);

    auto* barraAuditoria = new QHBoxLayout();
    btnAuditar_ = new QPushButton("Ejecutar Auditoria (Hilo Secundario)", central);
    barraProgreso_ = new QProgressBar(central);
    barraProgreso_->setRange(0, 100);
    barraProgreso_->setValue(0);
    lblEstadoHilo_ = new QLabel("Auditoria en espera.", central);
    barraAuditoria->addWidget(btnAuditar_);
    barraAuditoria->addWidget(barraProgreso_, 1);
    barraAuditoria->addWidget(lblEstadoHilo_);

    layoutPrincipal->addLayout(barraKpi);
    layoutPrincipal->addWidget(grupoRegistro);
    layoutPrincipal->addLayout(barraFiltros);
    layoutPrincipal->addWidget(tabla_, 1);
    layoutPrincipal->addLayout(barraAuditoria);
    setCentralWidget(central);
}

void MainWindow::refrescarTabla() {
    const auto lista = controlador_->obtenerFiltrados(
        txtBusqueda_->text(), cbFiltroEstado_->currentText());
    tabla_->setRowCount(static_cast<int>(lista.size()));
    for (int i = 0; i < static_cast<int>(lista.size()); ++i) {
        const auto& t = lista[static_cast<std::size_t>(i)];
        tabla_->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(t->getCodigo())));
        tabla_->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(t->obtenerTipo())));
        tabla_->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(t->getDni())));
        tabla_->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(t->getNombre())));
        tabla_->setItem(i, 4, new QTableWidgetItem(QString::fromStdString(t->getModalidadTasa())));
        tabla_->setItem(i, 5, new QTableWidgetItem(QString::number(t->calcularCostoFinal(), 'f', 2)));
        tabla_->setItem(i, 6, new QTableWidgetItem(QString::fromStdString(t->getEstado())));
    }
    actualizarIndicadores();
}

void MainWindow::actualizarIndicadores() {
    lblTotal_->setText(QString("Total: %1").arg(controlador_->contarTotal()));
    lblPendientes_->setText(QString("Pendientes: %1").arg(controlador_->contarPendientes()));
    lblUrgentes_->setText(QString("Urgentes: %1").arg(controlador_->contarUrgentes()));
    lblRecaudacion_->setText(
        QString("Recaudacion: S/ %1").arg(controlador_->obtenerRecaudacionTotal(), 0, 'f', 2));
}

void MainWindow::onRegistrarClicked() {
    if (controlador_->registrarTramite(txtCodigo_->text(),
                                       cbTipo_->currentText(),
                                       txtDni_->text(),
                                       txtNombre_->text(),
                                       cbModalidad_->currentText(),
                                       chkUrgente_->isChecked())) {
        txtDni_->clear();
        txtNombre_->clear();
        chkUrgente_->setChecked(false);
        txtCodigo_->setText(controlador_->generarSiguienteCodigo());
    }
}

void MainWindow::onAvanzarEstadoClicked() {
    int fila = tabla_->currentRow();
    if (fila < 0) {
        return;
    }
    const QString codigo = tabla_->item(fila, 0)->text();
    const QString actual = tabla_->item(fila, 6)->text();
    QString siguiente = "En Revision";
    if (actual == "En Revision") {
        siguiente = "Atendido";
    } else if (actual == "Atendido") {
        siguiente = "Pendiente";
    }
    controlador_->cambiarEstado(codigo, siguiente);
}

void MainWindow::onEliminarClicked() {
    int fila = tabla_->currentRow();
    if (fila < 0) {
        return;
    }
    controlador_->eliminarTramite(tabla_->item(fila, 0)->text());
}

void MainWindow::onOrdenarClicked() {
    controlador_->ordenarPorPrioridad();
}

void MainWindow::onAuditarClicked() {
    if (hiloAuditoria_ && hiloAuditoria_->isRunning()) {
        return;
    }
    btnAuditar_->setEnabled(false);
    barraProgreso_->setValue(0);
    lblEstadoHilo_->setText("Iniciando auditoria en segundo plano...");

    hiloAuditoria_ = new HiloProcesador(
        controlador_->crearSnapshotAuditoria(), "reporte_auditoria.txt", this);
    connect(hiloAuditoria_, &HiloProcesador::progresoActualizado,
            this, &MainWindow::onProgresoAuditoria);
    connect(hiloAuditoria_, &HiloProcesador::procesamientoFinalizado,
            this, &MainWindow::onAuditoriaFinalizada);
    connect(hiloAuditoria_, &QThread::finished,
            hiloAuditoria_, &QObject::deleteLater);
    hiloAuditoria_->start();
}

void MainWindow::onProgresoAuditoria(int porcentaje, const QString& detalle) {
    barraProgreso_->setValue(porcentaje);
    lblEstadoHilo_->setText(detalle);
}

void MainWindow::onAuditoriaFinalizada(const QString& resumen) {
    btnAuditar_->setEnabled(true);
    lblEstadoHilo_->setText(resumen);
    hiloAuditoria_ = nullptr;
}

void MainWindow::onErrorControlador(const QString& mensaje) {
    QMessageBox::warning(this, "Validacion de Expediente", mensaje);
}
