#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "qcustomplot.h"
#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    QVector<double> Xt, Yt, Tiempo, Bt;
    int Largo;
    QCPGraph *Xtiempo = nullptr;
    QCPGraph *Ytiempo = nullptr;
    QCPGraph *Btiempo = nullptr;


public slots:
    void Dibujar();
    void CargarArchivo();
    void CalcularEnergiaConsumida();
    void MostrarValores();

};
#endif // MAINWINDOW_H
