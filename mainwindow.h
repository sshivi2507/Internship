#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>
#include <QTimer>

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
    ~MainWindow() override;

private slots:
    void on_readButton_clicked();
    void on_saveButton_clicked();
    void updateProgress();

private:
    QString m_xmlData;
    QString m_saveFileName;

    Ui::MainWindow *m_ui;

    QTimer *m_timer;
    int m_progress;
};

#endif