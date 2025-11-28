#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <cstdio>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->Xplot->setInteraction(QCP::iRangeDrag, true);
    ui->Xplot->setInteraction(QCP::iRangeZoom, true);
    ui->Yplot->setInteraction(QCP::iRangeDrag, true);
    ui->Yplot->setInteraction(QCP::iRangeZoom, true);
    ui->Bplot->setInteraction(QCP::iRangeDrag, true);
    ui->Bplot->setInteraction(QCP::iRangeZoom, true);
    connect(ui->Dibujar_btn, SIGNAL(clicked(bool)), this, SLOT(Dibujar()));
    connect(ui->actionCargar_Archivo, SIGNAL(triggered()), this, SLOT(CargarArchivo()));
    connect(ui->CalcularBateriaEnRangoDet_btn, SIGNAL(clicked(bool)), this, SLOT(CalcularEnergiaConsumida()));
    connect(ui->VerVariablesEnt_btn, SIGNAL(clicked(bool)), this, SLOT(MostrarValores()));
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::Dibujar()
{
    if(Tiempo.isEmpty())
    {
        QMessageBox::information(this, "Error", "Faltan Datos");
        return;
    }
    double tmin = Tiempo.first();
    double tmax = Tiempo.last();

    ui->Xplot->xAxis->setRange(tmin, tmax);
    ui->Yplot->xAxis->setRange(tmin, tmax);
    ui->Bplot->xAxis->setRange(tmin, tmax);
    ui->Xplot->yAxis->setRange(-6, 6);
    ui->Yplot->yAxis->setRange(-15, 15);
    ui->Bplot->yAxis->setRange(0, 100);
    ui->Xplot->clearGraphs();
    ui->Yplot->clearGraphs();
    ui->Bplot->clearGraphs();
    ui->Xplot->addGraph();
    ui->Yplot->addGraph();
    ui->Bplot->addGraph();
    QPen penX;
    penX.setColor(Qt::red);
    penX.setWidth(2);
    ui->Xplot->graph(0)->setPen(penX);
    QPen penY;
    penY.setColor(Qt::green);
    penY.setWidth(2);
    ui->Yplot->graph(0)->setPen(penY);
    QPen penB;
    penB.setColor(Qt::blue);
    penB.setWidth(2);
    ui->Bplot->graph(0)->setPen(penB);
    ui->Xplot->graph(0)->setData(Tiempo, Xt);
    ui->Yplot->graph(0)->setData(Tiempo, Yt);
    ui->Bplot->graph(0)->setData(Tiempo, Bt);
    ui->Xplot->replot();
    ui->Yplot->replot();
    ui->Bplot->replot();
    qDebug() << "Graficas Actualizadas";
}

void MainWindow::CargarArchivo()
{
    QString Archivo = QFileDialog::getOpenFileName(this, "Cargar Archivo", "", "Todos (*.*)");
    if(Archivo.isEmpty())
    {
        return;
    }
    QByteArray LeerArchivo = Archivo.toLocal8Bit();
    FILE *f = fopen(LeerArchivo, "rb");
    if (f == NULL)
    {
        QMessageBox::information(this,"Informacion","No existe el archivo de configuracion");
        return;
    }

    fseek(f, 0, SEEK_END);
    int tamArchivo = ftell(f);
    fseek(f, 0, SEEK_SET);
    tamArchivo = tamArchivo / (4*sizeof(float));
    qDebug() << "Tamaño del archivo: " << tamArchivo;

    Largo = (int)tamArchivo;
    Xt.resize(Largo);
    Yt.resize(Largo);
    Tiempo.resize(Largo);
    Bt.resize(Largo);
    float XtF, YtF, TiempoF, BtF;

    for(int i=0; i<Largo; i++)
    {
        fread(&XtF, sizeof(float), 1, f);
        Xt[i] = XtF;
        qDebug() << "Xt[" << i << "]: " << Xt[i];
        fread(&YtF, sizeof(float), 1, f);
        Yt[i] = YtF;
        qDebug() << "Yt[" << i << "]: " << Yt[i];
        fread(&TiempoF, sizeof(float), 1, f);
        Tiempo[i] = TiempoF;
        qDebug() << "Tiempo[" << i << "]: " << Tiempo[i];
        fread(&BtF, sizeof(float), 1, f);
        Bt[i] = BtF;
        qDebug() << "Bt[" << i << "]: " << Bt[i];
    }

    fclose(f);
}

void MainWindow::CalcularEnergiaConsumida()
{
    if(Tiempo.isEmpty())
    {
        QMessageBox::information(this, "Error", "Faltan Datos");
        return;
    }
    double EnergiaObtenida = 0.0; //la calculo como el area debajo de la curva entre los puntos indicados
    double tmin = ui->tmin_txt->text().toDouble();
    double tmax = ui->tmax_txt->text().toDouble();
    QVector<double> X, Y;

    //interpolacion para punto inicial y final
    int Ninicial = 0;
    while(Ninicial < Bt.size()-1 && Bt[Ninicial +1] < tmin)
    {
        Ninicial++;
    }
    double x1temp = Bt[Ninicial];
    double x2temp = Bt[Ninicial+1];
    double y1temp = Tiempo[Ninicial];
    double y2temp = Tiempo[Ninicial+1];
    double pendiente = (y2temp - y1temp) / (x2temp - x1temp);
    double Fy = y1temp + pendiente * (tmin - x1temp);
    X.push_back(tmin);
    Y.push_back(Fy);
    for(int i=0; i<Bt.size(); i++)
    {
        if(Bt[i] > tmin && Bt[i] < tmax)
        {
            X.push_back(Bt[i]);
            Y.push_back(Tiempo[i]);
        }
    }
    int Nfinal = 0;
    while(Nfinal < Bt.size()-1 && Bt[Nfinal +1] < tmax)
    {
        Nfinal++;
    }
    double x1temp1 = Bt[Nfinal];
    double x2temp1 = Bt[Nfinal+1];
    double y1temp1 = Tiempo[Nfinal];
    double y2temp1 = Tiempo[Nfinal+1];
    double pendiente1 = (y2temp1 - y1temp1) / (x2temp1 - x1temp1);
    double Fy1 = y1temp1 + pendiente1 * (tmax - x1temp1);
    X.push_back(tmax);
    Y.push_back(Fy1);

    //calculo el area
    for(int i=0; i<X.size()-1; i++)
    {
        double base = X[i+1] - X[i];
        double alturaPromedio =  (Y[i] + Y[i+1]) / 2.0;
        EnergiaObtenida = EnergiaObtenida + abs((base * alturaPromedio));
    }
    ui->Energia_txt->setText(QString::number(EnergiaObtenida));
}

void MainWindow::MostrarValores()
{
    if(Tiempo.isEmpty())
    {
        QMessageBox::information(this, "Error", "Faltan Datos");
        return;
    }
    double TiempoVariable = ui->tiempo_txt->text().toDouble();
    int iAprox = -1;
    for(int i=0; i<Largo; i++)
    {
        if(Tiempo[i] > TiempoVariable)
        {
            iAprox = i-1;
            i = Largo;
        }
        else if(Tiempo[i] == TiempoVariable)
        {
            iAprox = i;
        }
    }
    ui->Xt_txt->setText(QString::number(Xt[iAprox]));
    ui->Yt_txt->setText(QString::number(Yt[iAprox]));
    ui->Bt_txt->setText(QString::number(Bt[iAprox]));
}
