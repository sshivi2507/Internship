#ifndef MAINWINDOW_H
#define MAINWINDOW_H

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

    explicit MainWindow(QWidget *parent = nullptr);

    ~MainWindow();


private slots:

    void on_btnAssign_clicked();

    void on_btnEdit_clicked();

    void on_btnDelete_clicked();

    void on_btnSave_clicked();

    void on_btnLoad_clicked();


private:

    Ui::MainWindow *ui;


    void initializeComboBoxes();

    void initializeTable();


    bool mappingExists(const QString &signal,
                       const QString &component);


    bool isValidMapping(const QString &signal,
                        const QString &component);

};

#endif