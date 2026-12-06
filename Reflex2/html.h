/*
  Relfex 2
  code: Przemysłąw R. Pietraszczyk
  date: 11-07-2021
  licence: GPL v.3
  editor: Atom
*/


#ifndef HTML_H
#define HTML_H

//#include <string>
//#include <iostream>
#include <QString>
#include <QDebug>
#include <QWidget>
#include <QTextEdit>
class HTML : public QTextEdit {

public:
    HTML();
    ~HTML();
    void doctype();
    void open_html(QString lang);
    void head(); // w tym meta
    void open_body();
    void open_table();
    void row_name(QString name);
    void row_info();
    void row_data(QString answer, QString falstart, QString timeout, int n);
    void row_sum(int row, bool google);
    void close_table();
    void close_body();
    void close_html();
    void hand();
    void row_sum_generic(QString a, QString f, QString t);
    void row_average(int row, bool google);
    void row_average_generic(QString a, QString f, QString t);


    QString get();
    void print();
    //void save(QString path, QString filename);
private:
    QString content;
};
#endif
