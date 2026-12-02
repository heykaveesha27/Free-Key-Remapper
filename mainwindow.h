#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <windows.h>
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

private slots:


    void on_pushButton_4_clicked();

    void on_actionExit_2_triggered();

    void on_actionSave_2_triggered();

    void loadProfile(const QString& profileName);


    void loadDefaultProfile();

    void on_profileComboBox_currentTextChanged(const QString &arg1);



    void on_profileComboBox_textActivated(const QString &arg1);

    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

    void on_actionSave_as_triggered();

    void on_actionAbout_2_triggered();

private:
    Ui::MainWindow *ui;

    HHOOK hook = nullptr;
    QStringList keys;

    QMap<QString, QString> mappings;
    QMap<QString, QJsonObject> profileMappings;
    QString getProfilesFilePath();
    QJsonObject loadAllProfiles();
    bool saveAllProfiles(const QJsonObject& allProfiles);
    void refreshProfileComboBox();
};
#endif // MAINWINDOW_H
