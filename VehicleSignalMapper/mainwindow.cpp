#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QFileDialog>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    initializeComboBoxes();
    initializeTable();
}


MainWindow::~MainWindow()
{
    delete ui;
}



void MainWindow::initializeComboBoxes()
{
    ui->cmbSignal->addItem("Speed");
    ui->cmbSignal->addItem("RPM");
    ui->cmbSignal->addItem("Fuel Level");
    ui->cmbSignal->addItem("Temperature");


    ui->cmbComponent->addItem("Speedometer");
    ui->cmbComponent->addItem("RPM Meter");
    ui->cmbComponent->addItem("Fuel Gauge");
    ui->cmbComponent->addItem("Temperature Display");
}



void MainWindow::initializeTable()
{
    ui->tableMappings->setColumnCount(2);

    QStringList headers;

    headers << "Vehicle Signal"
            << "Cluster Component";

    ui->tableMappings->setHorizontalHeaderLabels(headers);

    ui->tableMappings->horizontalHeader()
        ->setStretchLastSection(true);

    ui->tableMappings->setSelectionBehavior(
        QAbstractItemView::SelectRows);
}



void MainWindow::on_btnAssign_clicked()
{
    QString signal =
        ui->cmbSignal->currentText();


    QString component =
        ui->cmbComponent->currentText();



    if(!isValidMapping(signal, component))
    {
        QMessageBox::warning(
            this,
            "Invalid Mapping",
            "This signal cannot be assigned to this component.");

        return;
    }



    if(mappingExists(signal, component))
    {
        QMessageBox::warning(
            this,
            "Duplicate Mapping",
            "This mapping already exists.");

        return;
    }



    int row =
        ui->tableMappings->rowCount();



    ui->tableMappings->insertRow(row);



    ui->tableMappings->setItem(
        row,
        0,
        new QTableWidgetItem(signal));



    ui->tableMappings->setItem(
        row,
        1,
        new QTableWidgetItem(component));
}




void MainWindow::on_btnEdit_clicked()
{
    int row =
        ui->tableMappings->currentRow();



    if(row < 0)
    {
        QMessageBox::warning(
            this,
            "Selection Required",
            "Select a mapping first.");

        return;
    }



    QString signal =
        ui->cmbSignal->currentText();


    QString component =
        ui->cmbComponent->currentText();



    if(!isValidMapping(signal, component))
    {
        QMessageBox::warning(
            this,
            "Invalid Mapping",
            "Wrong signal component combination.");

        return;
    }



    ui->tableMappings->setItem(
        row,
        0,
        new QTableWidgetItem(signal));



    ui->tableMappings->setItem(
        row,
        1,
        new QTableWidgetItem(component));
}




void MainWindow::on_btnDelete_clicked()
{
    int row =
        ui->tableMappings->currentRow();



    if(row < 0)
    {
        QMessageBox::warning(
            this,
            "Selection Required",
            "Select a mapping first.");

        return;
    }



    ui->tableMappings->removeRow(row);
}




void MainWindow::on_btnSave_clicked()
{
    QString fileName =
        QFileDialog::getSaveFileName(
            this,
            "Save Configuration",
            "",
            "XML Files (*.xml)");



    if(fileName.isEmpty())
        return;



    QFile file(fileName);



    if(!file.open(QIODevice::WriteOnly |
                   QIODevice::Text))
    {
        QMessageBox::warning(
            this,
            "Error",
            "Cannot save file.");

        return;
    }



    QTextStream out(&file);



    out << "<VehicleConfiguration>\n";



    for(int i = 0;
         i < ui->tableMappings->rowCount();
         i++)
    {

        out << " <Mapping>\n";


        out << "  <Signal>"
            << ui->tableMappings->item(i,0)->text()
            << "</Signal>\n";


        out << "  <Component>"
            << ui->tableMappings->item(i,1)->text()
            << "</Component>\n";


        out << " </Mapping>\n";
    }



    out << "</VehicleConfiguration>";



    file.close();



    QMessageBox::information(
        this,
        "Saved",
        "Configuration saved successfully.");
}




void MainWindow::on_btnLoad_clicked()
{
    QString fileName =
        QFileDialog::getOpenFileName(
            this,
            "Load Configuration",
            "",
            "XML Files (*.xml)");



    if(fileName.isEmpty())
        return;



    QFile file(fileName);



    if(!file.open(QIODevice::ReadOnly |
                   QIODevice::Text))
    {
        QMessageBox::warning(
            this,
            "Error",
            "Cannot open file.");

        return;
    }



    ui->tableMappings->setRowCount(0);



    QTextStream in(&file);



    while(!in.atEnd())
    {
        QString line =
            in.readLine().trimmed();



        if(line == "<Mapping>")
        {
            QString signalLine =
                in.readLine().trimmed();



            QString componentLine =
                in.readLine().trimmed();



            QString signal =
                signalLine
                    .remove("<Signal>")
                    .remove("</Signal>");



            QString component =
                componentLine
                    .remove("<Component>")
                    .remove("</Component>");



            int row =
                ui->tableMappings->rowCount();



            ui->tableMappings->insertRow(row);



            ui->tableMappings->setItem(
                row,
                0,
                new QTableWidgetItem(signal));



            ui->tableMappings->setItem(
                row,
                1,
                new QTableWidgetItem(component));
        }
    }



    file.close();



    QMessageBox::information(
        this,
        "Loaded",
        "Configuration loaded successfully.");
}




bool MainWindow::mappingExists(
    const QString &signal,
    const QString &component)
{

    for(int i = 0;
         i < ui->tableMappings->rowCount();
         i++)
    {

        if(ui->tableMappings->item(i,0)->text() == signal &&
            ui->tableMappings->item(i,1)->text() == component)
        {
            return true;
        }
    }


    return false;
}




bool MainWindow::isValidMapping(
    const QString &signal,
    const QString &component)
{

    if(signal == "Speed" &&
        component == "Speedometer")
        return true;


    if(signal == "RPM" &&
        component == "RPM Meter")
        return true;


    if(signal == "Fuel Level" &&
        component == "Fuel Gauge")
        return true;


    if(signal == "Temperature" &&
        component == "Temperature Display")
        return true;


    return false;
}