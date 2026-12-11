#include "timer.h"
#include <QDebug>
#include <QtGamepad/QGamepad>
#include <QDir>
#include <QDebug>
#include <QLoggingCategory>

//#include <iostream>
//#include <string>


MessageTimer::MessageTimer(QLabel *infoLabel, QPushButton *button, Message *m, Patient *p)
{
    // create a timer
    timer = new QTimer(this);
    info = infoLabel;
    message_button = button;
    msg = m;
    patient = p;
    //msec=0;
    access_message = new int(0);
    //*access_message=0;



    play_start = new QMediaPlayer;
    QDir dir(".");
    #if WINDOWS
    QString wav(dir.absolutePath());
    wav += "\\wav\\start.wav";
    #elif LINUX
    //dir.setCurrent("/opt/pietraszczyk/reflex2");
    dir.setCurrent("/opt/pietraszczyk/reflex2");

    QString wav(dir.absolutePath());
    wav += "/wav/start.wav";
    #endif
    play_start->setMedia(QUrl::fromLocalFile(wav));
    play_start->setVolume(100);



    // setup signal and slot
    connect(timer, SIGNAL(timeout()),
          this, SLOT(message()));



    // msec
    timer->start(1);
}

MessageTimer::~MessageTimer()
{
  //delete m_gamepad;
}

int MessageTimer::getNTime()
{
  return n_time;
}

void MessageTimer::Reset(int n)
{
  msec=n;
}

int MessageTimer::getMSec()
{
  return msec;
}

void MessageTimer::SetCount(int c)
{
  count = c;
}

void MessageTimer::SetNTime(int n)
{
  n_time = n;
}

void MessageTimer::SetAccessMessage(int *b)
{
  access_message = b;
}

void MessageTimer::SetCycles(int n)
{
  cycles = n;
}

void MessageTimer::SetTimeout(int n)
{
  timeout = n;
}
/*
void MessageTimer::ChangeAccess(bool *b)
{
  access_go=b;
}
*/
void MessageTimer::message()
{
    char tab[10][5] = {{"1"},{"2"},{"3"},{"4"},{"5"},{"6"},{"7"},{"8"},{"9"},{"10"}};
    //int count = 1000;
    //int nano_timeout;
    //int n_time;

    if (*access_message==1){
      if (count--==1000){
      //n_time=count/1000;
      //nano_timeout=n_time;
        // Odlicznaie
        if (n_time-->=0){
          QString str(&tab[n_time][0]);
          info->setText(str);
          msg->view(&tab[n_time][0]);

        }
        if (n_time < timeout){
          QString str("Czas minął");
          info->setText(str);
          msg->view("Czas minął");
          *access_message=0;
          access_go=true;
          message_button->setEnabled(true);
          qDebug() << "Start msec: "<< msec;
          patient->add(0, 0, msec);

        }
        else if (n_time==-1) {
          QString str("Start");
          info->setText(str);
          msg->view("Start");
          msec=0;  //liczymy teraz od startu
          qDebug() << "Start msec: "<< msec;
          play_start->play();
        }
/*
      if (--nano_timeout < -5){

      }
      */
        qDebug() << "Timer... n_time: "<< n_time<< " msec" << msec;

      }
    if (count==0) count=1000;
    msec++;

  }
}
