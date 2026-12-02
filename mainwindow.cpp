#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <windows.h>
#include <sstream>
#include <ctime>
#include <fstream>
#include <iostream>
#include <QInputDialog>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QMessageBox>



QMap<int, int> g_mappings;

LRESULT CALLBACK KeyboardProc(int nCode, WPARAM wParam, LPARAM lParam){
    if (nCode == HC_ACTION){
        KBDLLHOOKSTRUCT* kbdStruct = (KBDLLHOOKSTRUCT*)lParam;

        if(kbdStruct->flags & LLKHF_INJECTED){
            return CallNextHookEx(
                nullptr,
                nCode,
                wParam,
                lParam
                );
        }

        if( ( wParam==WM_SYSKEYDOWN || wParam == WM_KEYDOWN)){
            if(g_mappings.contains(kbdStruct->vkCode)){

                int replacement = g_mappings[kbdStruct->vkCode];

                INPUT input{};

                input.type=INPUT_KEYBOARD;
                input.ki.wVk=replacement;

                if(wParam==WM_KEYUP||wParam==WM_SYSKEYUP){
                    input.ki.dwFlags=KEYEVENTF_KEYUP;
                }
                //inputs[1].type=INPUT_KEYBOARD;
                //inputs[1].ki.wVk=replacement;
                //inputs[1].ki.dwFlags=KEYEVENTF_KEYUP;
                qDebug()<<"Remapping"<<kbdStruct->vkCode<<"to"<<replacement;
                SendInput(1,&input,sizeof(INPUT));

                return 1;
            }
             qDebug()<<"Pressed VK:"<<kbdStruct->vkCode;
        }
}


    return CallNextHookEx(NULL,nCode,wParam,lParam);

}


int keyToVK(const QString& key)
{
    // Letters A-Z
    if (key.length() == 1 && key[0].isLetter())
        return key[0].toLatin1();

    // Numbers 0-9
    if (key.length() == 1 && key[0].isDigit())
        return key[0].toLatin1();

    // Special keys
    if (key == "Space")       return VK_SPACE;
    if (key == "Enter")       return VK_RETURN;
    if (key == "Backspace")   return VK_BACK;
    if (key == "Tab")         return VK_TAB;
    if (key == "Esc")         return VK_ESCAPE;
    if (key == "CapsLock")    return VK_CAPITAL;
    if (key == "Delete")      return VK_DELETE;
    // Shift
    if (key == "Left Shift")  return VK_LSHIFT;
    if (key == "Right Shift") return VK_RSHIFT;

    // Ctrl
    if (key == "Left Ctrl")   return VK_LCONTROL;
    if (key == "Right Ctrl")  return VK_RCONTROL;

    // Alt
    if (key == "Left Alt")    return VK_LMENU;
    if (key == "Right Alt")   return VK_RMENU;

    //Windows
    if (key=="Left Windows") return VK_LWIN;
    if (key=="Right Windows") return VK_RWIN;

    // Function keys
    if (key == "F1")  return VK_F1;
    if (key == "F2")  return VK_F2;
    if (key == "F3")  return VK_F3;
    if (key == "F4")  return VK_F4;
    if (key == "F5")  return VK_F5;
    if (key == "F6")  return VK_F6;
    if (key == "F7")  return VK_F7;
    if (key == "F8")  return VK_F8;
    if (key == "F9")  return VK_F9;
    if (key == "F10") return VK_F10;
    if (key == "F11") return VK_F11;
    if (key == "F12") return VK_F12;

    // Numpad
    if (key == "num 0") return VK_NUMPAD0;
    if (key == "num 1") return VK_NUMPAD1;
    if (key == "num 2") return VK_NUMPAD2;
    if (key == "num 3") return VK_NUMPAD3;
    if (key == "num 4") return VK_NUMPAD4;
    if (key == "num 5") return VK_NUMPAD5;
    if (key == "num 6") return VK_NUMPAD6;
    if (key == "num 7") return VK_NUMPAD7;
    if (key == "num 8") return VK_NUMPAD8;
    if (key == "num 9") return VK_NUMPAD9;

    if (key == "Num Lock")  return VK_NUMLOCK;
    if (key == "num +")     return VK_ADD;
    if (key == "num -")     return VK_SUBTRACT;
    if (key == "num *")     return VK_MULTIPLY;
    if (key == "num /")     return VK_DIVIDE;

    // Common punctuation
    if (key == ",")  return VK_OEM_COMMA;
    if (key == ".")  return VK_OEM_PERIOD;
    if (key == "/")  return VK_OEM_2;
    if (key == "\\") return VK_OEM_5;
    if (key == "[")  return VK_OEM_4;
    if (key == "]")  return VK_OEM_6;

    return 0;
}
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    keys = {
        "A", "B", "C", "D", "E",
        "F", "G", "H", "I", "J",
        "K", "L", "M", "N", "O",
        "P", "Q", "R", "S", "T",
        "U", "V", "W", "X", "Y", "Z",
        "0","1","2","3","4","5","6","7","8","9",
        "num 1","num 2", "num 3","num 4", "num 5", "num 6","num 7", "num 8","num 9", "num 0",
        "Num Lock","num /","num *","num +","num -","num Enter",
        ",",".","/","\\","]","[",
        "Delete",
        "Esc",
        "Tab",
        "CapsLock",
        "Left Shift",
        "Right Shift",
        "Left Ctrl",
        "Right Ctrl",
        "Left Alt",
        "Right Alt",
        "Left Windows",
        "Right Windows",
        "Space",
        "Enter",
        "Backspace",
        "F1","F2","F3","F4","F5",
        "F6","F7","F8","F9","F10",
        "F11","F12"
    };
    ui->combo_1->addItems(keys);
    ui->combo_2->addItems(keys);


    hook = SetWindowsHookEx(
        WH_KEYBOARD_LL,
        KeyboardProc,
        nullptr,
        0);

    if(!hook){
        qDebug()<<"Failed to install hook";
    }

    QJsonObject json;
    for (auto it=mappings.begin();
         it!=mappings.end();
         it++){
        json[it.key()]=it.value();
    }
    ui->pushButton->setFlat(true);
    ui->pushButton_2->setFlat(true);
    ui->pushButton_3->setFlat(true);
    ui->pushButton_4->setFlat(true);
    refreshProfileComboBox();
   loadDefaultProfile();

}

QString MainWindow::getProfilesFilePath(){
    return QCoreApplication::applicationDirPath()+"/profiles.json";
}

MainWindow::~MainWindow()
{
    if(hook)UnhookWindowsHookEx(hook);

    delete ui;
}


void MainWindow::on_pushButton_4_clicked()
{


    QString source = ui->combo_1->currentText();
    QString target= ui->combo_2->currentText();

    if(source==target) return;

        int srcVK = keyToVK(source);
    int dstVK=keyToVK(target);

        if(srcVK==0 || dstVK==0)return;

    mappings[source]=target;

    g_mappings[keyToVK(source)]=dstVK;


    ui->listWidget->clear();
    for(auto it=mappings.begin();it !=mappings.end();++it){
         ui->listWidget->addItem(it.key()+" for "+it.value());
    }


    std::cout<<"Keyboard remapping active. Press Ctrl+C to exit.\n";
    qDebug()<<"Source VK:"<<srcVK;
    qDebug()<<"Target VK:"<<dstVK;


}


void MainWindow::refreshProfileComboBox(){

    QSignalBlocker blocker(ui->profileComboBox);

     ui->profileComboBox->clear();
  //  qDebug()<<"ui:"<<ui;
    //qDebug()<<"combo:"<<ui->profileComboBox;
   //  ui->profileComboBox->blockSignals(true);

    QJsonObject allProfiles=loadAllProfiles();

    QJsonObject profiles=allProfiles["profiles"].toObject();

    qDebug()<<"Profiles loaded:"<<profiles;
    for(auto it=profiles.begin();it != profiles.end();++it){
        qDebug()<<"Adding profiles: "<<it.key();
        ui->profileComboBox->addItem(it.key());
    }
    ui->profileComboBox->blockSignals(false);
}

void MainWindow::on_actionExit_2_triggered()
{
    this->close();
}

void MainWindow::loadProfile(const QString& profileName){
    QJsonObject allProfiles=loadAllProfiles();
    QJsonObject profiles=allProfiles["profiles"].toObject();

    if(!profiles.contains(profileName)) return;
    QJsonObject profile=profiles[profileName].toObject();
    mappings.clear();
    g_mappings.clear();
    ui->listWidget->clear();

    for (auto it=profile.begin(); it!=profile.end();++it){
        QString source=it.key();
        QString target=it.value().toString();
        mappings[source]=target;
        g_mappings[keyToVK(source)]=keyToVK(target);
        ui->listWidget->addItem(source+" for "+target);

    }
}

void MainWindow::loadDefaultProfile(){
    QJsonObject allProfiles=loadAllProfiles();
    if(allProfiles.isEmpty()) return;


    QString lastUsed=allProfiles["lastUsed"].toString();
    ui->profileComboBox->setCurrentText(lastUsed);
    loadProfile(lastUsed);
}

QJsonObject MainWindow::loadAllProfiles(){
    QFile file(getProfilesFilePath());
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)){
        return QJsonObject();
    }
    qDebug()<<"loading Profiles";
    QJsonDocument doc=QJsonDocument::fromJson(file.readAll());

    file.close();
    return doc.isObject()?doc.object():QJsonObject();
}

bool MainWindow::saveAllProfiles(const QJsonObject &allProfiles){
    qDebug()<<"Saving profile...";
    QFile file(getProfilesFilePath());
    if(!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)){
        return false;
    }

    file.write(QJsonDocument(allProfiles).toJson(QJsonDocument::Indented));
    file.close();
    qDebug()<<getProfilesFilePath();
    return true;
}

void MainWindow::on_actionSave_2_triggered()
{
    bool ok=false;

    QString profileName = QInputDialog::getText(
        this,
        "Save",
        "Enter profile name:",
        QLineEdit::Normal,
        "",
        &ok
        );

    if (ok && !profileName.trimmed().isEmpty()){
        QJsonObject allProfiles=loadAllProfiles();

        QJsonObject newProfileData;

        for(auto it=mappings.begin();it!=mappings.end();++it){
            newProfileData[it.key()]=it.value();
        }

        QJsonObject profiles=allProfiles["profiles"].toObject();
         profiles[profileName]=newProfileData;
        allProfiles["profiles"]=profiles;

        allProfiles["lastUsed"]=profileName;

        if(saveAllProfiles(allProfiles)){
            refreshProfileComboBox();

            ui->profileComboBox->setCurrentText(profileName);
        }else{
            QMessageBox::warning(this,"Error","Failed to save profile to profile.json");
        }
    }
}



void MainWindow::on_profileComboBox_currentTextChanged(const QString &profileName)
{

    QJsonObject allProfiles=loadAllProfiles();
    QJsonObject profiles=allProfiles["profiles"].toObject();
    if(!profiles.contains(profileName)) return;
    QJsonObject profile=profiles[profileName].toObject();
    mappings.clear();
    g_mappings.clear();
    ui->listWidget->clear();
    ui->profileComboBox->setCurrentText(profileName);
    for(auto it=profile.begin();it !=profile.end();++it){
        QString source=it.key();
        QString target=it.value().toString();
        mappings[source]=target;

        g_mappings[keyToVK(source)]=keyToVK(target);
        ui->listWidget->addItem(source+" for "+target);
    }

}


void MainWindow::on_profileComboBox_textActivated(const QString& profileName)
{
    loadProfile(profileName);
    ui->profileComboBox->setCurrentText(profileName);
    qDebug()<<"text activated";
    //refreshProfileComboBox();
}


void MainWindow::on_pushButton_clicked()
{
    mappings.clear();
    g_mappings.clear();
    ui->listWidget->clear();
}



void MainWindow::on_pushButton_2_clicked()
{
    /*
    QString lastUsed=allProfiles["lastUsed"].toString();


    QJsonObject newProfiles=profiles.remove(lastUsed);
    for(auto it=newProfiles.begin();it !=newProfiles.end();it++){
        ui->profileComboBox->addItem(it.key());
    }
    ui->profileComboBox->setCurrentText();*/
    QJsonObject allProfiles=loadAllProfiles();
    QJsonObject profiles=allProfiles["profiles"].toObject();
    QString currentProfile=ui->profileComboBox->currentText();
    int currentIndex=ui->profileComboBox->currentIndex();

    int nextIndex=(currentIndex+1)%ui->profileComboBox->count();

    QString nextProfile = ui->profileComboBox->itemText(nextIndex);

    profiles.remove(currentProfile);

    allProfiles["profiles"]=profiles;
    allProfiles["lastUsed"]=nextProfile;
    QJsonObject nextObject = allProfiles;
    saveAllProfiles(allProfiles);
    refreshProfileComboBox();
    mappings.clear();
    g_mappings.clear();
    ui->listWidget->clear();
    ui->profileComboBox->setCurrentText(nextProfile);
    QJsonObject newProfile = profiles[nextProfile].toObject();
    for(auto it=newProfile.begin();it!=newProfile.end();++it){
        QString source=it.key();
        QString target=it.value().toString();
         mappings[source]=target;
        g_mappings[keyToVK(source)]=keyToVK(target);
        ui->listWidget->addItem(source+" for "+target);
    }
}


void MainWindow::on_actionSave_as_triggered()
{
    bool ok=false;

    QString profileName = QInputDialog::getText(
        this,
        "Save",
        "Enter profile name:",
        QLineEdit::Normal,
        "",
        &ok
        );

    if (!ok || profileName.trimmed().isEmpty()) return;

    profileName=profileName.trimmed();
    QJsonObject allProfiles=loadAllProfiles();
    QJsonObject profiles=allProfiles["profiles"].toObject();

    if (profiles.contains(profileName))
    {
        auto result = QMessageBox::question(
            this,
            "Overwrite Profile",
            QString("A profile named \"%1\" already exists.\n\nOverwrite it?")
                .arg(profileName),
            QMessageBox::Yes | QMessageBox::No
            );

        if(result == QMessageBox::No)
            return;
    }

    QJsonObject newProfileData;

    for(auto it=mappings.begin();it != mappings.end();++it){
        newProfileData[it.key()]=it.value();
    }

    profiles[profileName]=newProfileData;
    allProfiles["profiles"]=profiles;
    allProfiles["lastUsed"]=profileName;

    if(saveAllProfiles(allProfiles)){
        refreshProfileComboBox();
        ui->profileComboBox->setCurrentText(profileName);
    }else{
        QMessageBox::warning(
            this,
            "Error",
            "Failed to save profile to profiles.json.");
    }


}


void MainWindow::on_actionAbout_2_triggered()
{
    QMessageBox msg(this);
    msg.setWindowTitle("Free Key Remapper");
    msg.setText(
        "<h3>Free Key Remapper</h3>"
        "<p>Version 1.0<br>An open source lightweight keyboard remapping tool.<br>For contributions :- <a href='https://github.com/yourusername/key-remapper'>the github repo</a></p>"


        );


    msg.setStyleSheet(
        "QMessageBox {"
        "    background-color: whitesmoke;"
        "}"
        "QLabel {"
        "    color: black;"
        "    font-size: 10pt;"
        "}"
        "QPushButton {"
        "    border: 1px solid #adadad;"
        "    background-color: whitesmoke;"
        "    border-radius: 2px;"
        "   width:75px;"
        "height:25px;"
        "}"
        "QPushButton:hover {"
        "    border: 1px solid #0078d4;"
        "    background-color: #e5f1fb;"
        "}"
        "QPushButton:pressed {"
        "    background-color: #cce4f7;"
        "}"
        );
    msg.exec();
}



