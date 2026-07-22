#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QIODevice>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_ui(new Ui::MainWindow)
{
    m_ui->setupUi(this);

    m_ui->saveButton->setEnabled(false);
    m_ui->statusLabel->setText("No XML Loaded");
}

MainWindow::~MainWindow()
{
    delete m_ui;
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
        QMessageBox::warning(
            this,
            "Error",
            "Unable to open XML file.");
        return;
    }

    QTextStream in(&file);
    m_xmlData = in.readAll();
    file.close();

    m_ui->statusLabel->setText("XML Loaded Successfully");
    m_ui->saveButton->setEnabled(true);
}

void MainWindow::on_saveButton_clicked()
{
    if (m_xmlData.isEmpty())
    {
        QMessageBox::warning(
            this,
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
        QMessageBox::warning(
            this,
            "Error",
            "Unable to save XML file.");
        return;
    }

    QTextStream out(&file);
    out << m_xmlData;
    file.close();

    QMessageBox::information(
        this,
        "Success",
        "XML File Saved Successfully.");
}