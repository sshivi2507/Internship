#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QIODevice>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);


    ui->saveButton->setEnabled(false);


    ui->statusLabel->setText("No XML Loaded");
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_readButton_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(
        this,
        "Open XML File",
        "",
        "XML Files (*.xml)");

    if (fileName.isEmpty())
        return;

    QFile file(fileName);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QMessageBox::warning(this,
                             "Error",
                             "Unable to open XML file.");
        return;
    }

    QTextStream in(&file);
    xmlData = in.readAll();
    file.close();

    ui->statusLabel->setText("XML Loaded Successfully");

    ui->saveButton->setEnabled(true);
}

void MainWindow::on_saveButton_clicked()
{
    if (xmlData.isEmpty())
    {
        QMessageBox::warning(this,
                             "Error",
                             "No XML data loaded.");
        return;
    }

    QString fileName = QFileDialog::getSaveFileName(
        this,
        "Save XML File",
        "",
        "XML Files (*.xml)");

    if (fileName.isEmpty())
        return;

    QFile file(fileName);

    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QMessageBox::warning(this,
                             "Error",
                             "Unable to save XML file.");
        return;
    }

    QTextStream out(&file);
    out << xmlData;
    file.close();

    QMessageBox::information(this,
                             "Success",
                             "XML File Saved Successfully.");
}