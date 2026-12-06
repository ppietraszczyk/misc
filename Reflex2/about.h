/*
  Relfex 2
  code: Przemysłąw R. Pietraszczyk
  date: 11-07-2021
  licence: GPL v.3
  editor: Atom
*/
#ifndef ABOUT_H
#define ABOUT_H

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

class DialogAbout: public QDialog {
    Q_OBJECT
public:
    explicit DialogAbout(QWidget *parent = nullptr);
    ~DialogAbout();


protected:
    void closeEvent(QCloseEvent *event);
signals:
    void closing();


};
#endif