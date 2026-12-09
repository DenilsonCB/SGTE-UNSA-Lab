#ifndef MAINWINDOW_LAB11_H
#define MAINWINDOW_LAB11_H

#include <QCheckBox>
#include <QComboBox>
#include <QLabel>
#include <QLineEdit>
#include <QMainWindow>
#include <QProgressBar>
#include <QPushButton>
#include <QTableWidget>
#include "controlador/ControladorTramites.h"
#include "controlador/HiloProcesador.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

private:
    ControladorTramites* controlador_;
    HiloProcesador* hiloAuditoria_ = nullptr;

    QLineEdit* txtCodigo_;
    QComboBox* cbTipo_;
    QLineEdit* txtDni_;
    QLineEdit* txtNombre_;
    QComboBox* cbModalidad_;
    QCheckBox* chkUrgente_;
    QPushButton* btnRegistrar_;

    QLineEdit* txtBusqueda_;
    QComboBox* cbFiltroEstado_;
    QPushButton* btnOrdenar_;
    QPushButton* btnAvanzarEstado_;
    QPushButton* btnEliminar_;
    QPushButton* btnAuditar_;

    QTableWidget* tabla_;
    QProgressBar* barraProgreso_;
    QLabel* lblTotal_;
    QLabel* lblPendientes_;
    QLabel* lblUrgentes_;
    QLabel* lblRecaudacion_;
    QLabel* lblEstadoHilo_;

    void construirInterfaz();
    void refrescarTabla();
    void actualizarIndicadores();

private slots:
    void onRegistrarClicked();
    void onAvanzarEstadoClicked();
    void onEliminarClicked();
    void onOrdenarClicked();
    void onAuditarClicked();
    void onProgresoAuditoria(int porcentaje, const QString& detalle);
    void onAuditoriaFinalizada(const QString& resumen);
    void onErrorControlador(const QString& mensaje);

public:
    explicit MainWindow(ControladorTramites* controlador, QWidget* parent = nullptr);
    ~MainWindow() override;
};

#endif // MAINWINDOW_LAB11_H
