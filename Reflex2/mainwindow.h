/*
  Relfex 2
  code: Przemysłąw R. Pietraszczyk
  date: 11-07-2021
  licence: GPL v.3
  editor: Atom
*/


#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QProgressBar>
#include <QString>

#include <QtCore/QObject>
#include <QtCore/QTimer>

#include "timer.h"
#include "dialog.h"
#include "about.h"
#include "patient.h"
#include "message.h"
#include "html.h"



QT_BEGIN_NAMESPACE
class QAction;
class QLabel;
class QMenu;
class QPushButton;
class QProgressBar;
class QString;
class QDialog;
class QLineEdit;
class QGamepad;
QT_END_NAMESPACE

//! [0]
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow();
    ~MainWindow();

//! [1]
private slots:
    void newFile();
    void save();
    void save_google();
    void print();
    void preference();
    void about();
    void aboutQt();
    void button();
    void progressbar();
    void viewMessage();

//    void nameEdited(QString &);

    //void on_action_progressbar();
//! [1]
protected:
   void keyPressEvent(QKeyEvent *event);

//! [2]
private:
    void createActions();
    void createMenus();
    void to_html(bool google);


    MessageTimer *message_timer; //(QLabel *infoLabel, int *c);
    DialogWindow * dialogWindow;
    DialogAbout *dialogAbout;
    QMediaPlayer *play_failstart;
    Patient patient;
    Message *messageWindow;
//! [3]
    QMenu *fileMenu;
    QMenu *optionMenu;
    //QMenu *formatMenu;
    QMenu *helpMenu;
    //QActionGroup *alignmentGroup;
    QAction *newAct;
    //QAction *openAct;
    QAction *saveAct;
    QAction *saveGoogleAct;
    QAction *printAct;
    QAction *exitAct;
    QAction *prefAct;
    QAction *aboutAct;
    QAction *aboutQtAct;
    QLabel *infoLabel;
    QPushButton *showMessage; // button
    QProgressBar * statusProgressBar;
    QLineEdit *name;

    unsigned int value;
    bool access_go;
    bool sec_go;
    //bool display_message;
    int access_message; // chodzi o adres
    int count;
    int cycles;
    bool first;
    QString namePatient;

    QGamepad *m_gamepad;
//! [2]
};
//! [3]

#endif
