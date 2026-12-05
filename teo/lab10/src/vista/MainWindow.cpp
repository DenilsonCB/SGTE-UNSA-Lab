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
    setWindowTitle("SGTE-UNSA Prototipo MVC (v0.5.0)");
    resize(820, 520);
    construirInterfaz();

    connect(controlador_, &ControladorTramites::tramitesActualizados,
            this, &MainWindow::refrescarTabla);
    connect(controlador_, &ControladorTramites::errorOcurrido,
            this, &MainWindow::onErrorControlador);
    connect(btnRegistrar_, &QPushButton::clicked,
            this, &MainWindow::onRegistrarClicked);
    connect(txtBusqueda_, &QLineEdit::textChanged,
            this, &MainWindow::refrescarTabla);

    txtCodigo_->setText(controlador_->generarSiguienteCodigo());
    refrescarTabla();
}

void MainWindow::construirInterfaz() {
    auto* central = new QWidget(this);
    auto* layoutPrincipal = new QVBoxLayout(central);

    auto* grupoRegistro = new QGroupBox("Registro de Expediente (Prototipo MVC)", central);
    auto* form = new QFormLayout(grupoRegistro);

    txtCodigo_ = new QLineEdit(grupoRegistro);
    txtCodigo_->setReadOnly(true);
    cbTipo_ = new QComboBox(grupoRegistro);
    cbTipo_->addItems({"Matricula", "Carta Practicas", "Grado Bachiller"});
    txtDni_ = new QLineEdit(grupoRegistro);
    txtDni_->setPlaceholderText("8 digitos numericos");
    txtNombre_ = new QLineEdit(grupoRegistro);
    txtNombre_->setPlaceholderText("Apellidos y nombres del estudiante");
    btnRegistrar_ = new QPushButton("Registrar Expediente", grupoRegistro);

    form->addRow("Codigo:", txtCodigo_);
    form->addRow("Tipo de tramite:", cbTipo_);
    form->addRow("DNI:", txtDni_);
    form->addRow("Estudiante:", txtNombre_);
    form->addRow("", btnRegistrar_);

    auto* barraBusqueda = new QHBoxLayout();
    txtBusqueda_ = new QLineEdit(central);
    txtBusqueda_->setPlaceholderText("Buscar por codigo, DNI, estudiante o tipo...");
    lblEstado_ = new QLabel("Total: 0 expedientes", central);
    barraBusqueda->addWidget(txtBusqueda_, 1);
    barraBusqueda->addWidget(lblEstado_);

    tabla_ = new QTableWidget(0, 5, central);
    tabla_->setHorizontalHeaderLabels({"Codigo", "Tipo", "DNI", "Estudiante", "Costo (S/)"});
    tabla_->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tabla_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tabla_->setSelectionBehavior(QAbstractItemView::SelectRows);

    layoutPrincipal->addWidget(grupoRegistro);
    layoutPrincipal->addLayout(barraBusqueda);
    layoutPrincipal->addWidget(tabla_, 1);
    setCentralWidget(central);
}

void MainWindow::refrescarTabla() {
    const auto lista = controlador_->buscar(txtBusqueda_->text());
    tabla_->setRowCount(static_cast<int>(lista.size()));
    for (int i = 0; i < static_cast<int>(lista.size()); ++i) {
        const auto& t = lista[i];
        tabla_->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(t->getCodigo())));
        tabla_->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(t->obtenerTipo())));
        tabla_->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(t->getDni())));
        tabla_->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(t->getNombre())));
        tabla_->setItem(i, 4, new QTableWidgetItem(QString::number(t->calcularCosto(), 'f', 2)));
    }
    lblEstado_->setText(QString("Mostrando %1 de %2 expedientes")
                            .arg(lista.size())
                            .arg(controlador_->contarTotal()));
}

void MainWindow::onRegistrarClicked() {
    if (controlador_->registrarTramite(txtCodigo_->text(),
                                       cbTipo_->currentText(),
                                       txtDni_->text(),
                                       txtNombre_->text())) {
        txtDni_->clear();
        txtNombre_->clear();
        txtCodigo_->setText(controlador_->generarSiguienteCodigo());
    }
}

void MainWindow::onErrorControlador(const QString& mensaje) {
    QMessageBox::warning(this, "Validacion de Expediente", mensaje);
}
