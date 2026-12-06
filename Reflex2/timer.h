/*
  Relfex 2
  code: Przemysłąw R. Pietraszczyk
  date: 11-07-2021
  licence: GPL v.3
  editor: Atom
*/


#ifndef MYTIMER_H
#define MYTIMER_H

#include <QtMultimedia/QMediaPlayer>
#include <QTimer>
#include <QString>
#include <QLabel>
#include <QPushButton>
#include <QKeyEvent>
#include "message.h"
#include "patient.h"
// Gamepads
//#include <QtCore/QObject>
//#include <QtCore/QTimer>

//QT_BEGIN_NAMESPACE
//class QGamepad;
//QT_END_NAMESPACE

class MessageTimer : public QObject
{
    Q_OBJECT
public:
    MessageTimer(QLabel *infoLabel, QPushButton *button, Message *msg, Patient *p);
    ~MessageTimer();
    void SetCycles(int n);
    void SetCount(int c);
    void SetNTime(int n);
    void SetTimeout(int n);
    void SetAccessMessage(int *b);
    void ChangeAccess(bool *b);
    int getNTime();
    void Reset(int n);
    int getMSec();
    QTimer *timer;

public slots:
    void message();

private:
  QLabel *info;
  QPushButton *message_button;
  QMediaPlayer *play_start;
  Message *msg;
  Patient *patient;
  int cycles;
  int count;
  int n_time;
  int timeout;
  int *access_message;
  bool access_go;
  int msec;

};

#endif
