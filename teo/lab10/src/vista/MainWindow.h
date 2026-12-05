#ifndef MAINWINDOW_LAB10_H
#define MAINWINDOW_LAB10_H

#include <QMainWindow>
#include <QComboBox>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include "controlador/ControladorTramites.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

private:
    ControladorTramites* controlador_;
    QLineEdit* txtCodigo_;
    QComboBox* cbTipo_;
    QLineEdit* txtDni_;
    QLineEdit* txtNombre_;
    QLineEdit* txtBusqueda_;
    QPushButton* btnRegistrar_;
    QTableWidget* tabla_;
    QLabel* lblEstado_;

    void construirInterfaz();
    void refrescarTabla();

private slots:
    void onRegistrarClicked();
    void onErrorControlador(const QString& mensaje);

public:
    explicit MainWindow(ControladorTramites* controlador, QWidget* parent = nullptr);
};

#endif // MAINWINDOW_LAB10_H
