/*
  Relfex 2
  code: Przemysłąw R. Pietraszczyk
  date: 11-07-2021
  licence: GPL v.3
  editor: Atom
*/


#ifndef MESSAGE_H
#define MESSAGE_H

#include <QApplication>
#include <QMainWindow>
#include <QPushButton>
#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QCloseEvent>
//#include <QSpinBox>
//#include <QComboBox>
#include <QDialog>

class Message: public QDialog {
    Q_OBJECT
public:
    explicit Message(QWidget *parent = nullptr);
    ~Message();
    void view(QString s);
private slots:
    void close();

//protected:
    //void closeEvent(QCloseEvent *event);
signals:
    void closing();

private:
    QLabel *label;
    QVBoxLayout *layout;


};
#endif
