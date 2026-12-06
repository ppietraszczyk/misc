/*
  Relfex 2
  code: Przemysłąw R. Pietraszczyk
  date: 11-07-2021
  licence: GPL v.3
  editor: Atom
*/
#ifndef DIALOG_H
#define DIALOG_H

#include <QApplication>
#include <QMainWindow>
#include <QPushButton>
#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QCloseEvent>
#include <QSpinBox>
#include <QComboBox>
#include <QDialog>

class DialogWindow: public QDialog {

//class DialogWindow: public QWidget {
    Q_OBJECT
public:
    explicit DialogWindow(QWidget *parent = nullptr);
    ~DialogWindow();
    int getCycles();
    int getCountdown();
    int getTimeout();

private slots: //- zmieniono specjalnie dla setTiemout
//public slots:
    void setCycles(int size);
    void setCountdown(int c);
    void setTimeout(int t);

protected:
    void closeEvent(QCloseEvent *event);
signals:
    void closing();


private:
    QSpinBox *cycles;
    QComboBox *countdown;
    QComboBox *timeout;
    int n_cycles;
    int n_countdown;
    int n_timeout;

};
#endif