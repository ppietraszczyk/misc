#include "dialog.h"

DialogWindow::DialogWindow(QWidget *parent):
    QDialog(parent)
//    QWidget(parent)

{
    this->setModal(true);
    // Dummy UI
    QVBoxLayout *layout = new QVBoxLayout(this);
    QLabel *l = new QLabel("Cykle:", this);
    cycles = new QSpinBox;
    cycles->setRange(5, 25);

    layout->addWidget(l);
    layout->addWidget(cycles);
    layout->addSpacing(24);

    QLabel *l2 = new QLabel("Odliczanie:", this);
    countdown = new QComboBox;
    countdown->addItem("3");
    countdown->addItem("5");
    countdown->addItem("10");
    countdown->addItem("0");

    layout->addWidget(l2);
    layout->addWidget(countdown);
    layout->addSpacing(24);

    QLabel *l3 = new QLabel("Czas minął:", this);
    timeout = new QComboBox;
    timeout->addItem("10");
    timeout->addItem("15");
    timeout->addItem("20");
    timeout->addItem("25");
    timeout->addItem("30");

    layout->addWidget(l3);
    layout->addWidget(timeout);
    layout->addSpacing(24);

    QPushButton *ok = new QPushButton("OK", this);
    //ok->setGeometry(QRect(QPoint(25,25), QSize(100,50)));
    layout->addWidget(ok);

    connect(ok, SIGNAL(clicked()), this, SLOT(close()));
    connect(timeout, SIGNAL(activated(int)), this, SLOT(setTimeout(int)));
    connect(countdown, SIGNAL(activated(int)), this, SLOT(setCountdown(int)));
    connect(cycles, SIGNAL(valueChanged(int)), this, SLOT(setCycles(int)));

}

DialogWindow::~DialogWindow() { }

void DialogWindow::closeEvent(QCloseEvent *event)
{
    emit closing();
    event->accept();
}


// puste sloty
void DialogWindow::setCycles(int size)
{
    n_cycles = size;
}

void DialogWindow::setCountdown(int c)
{
    n_countdown = c;
}

void DialogWindow::setTimeout(int t)
{
    n_timeout = t;
}

/*
void DialogWindow::exitSlot()
{
    DialogWindow::close();
}
*/
int DialogWindow::getCycles()
{
  return cycles->value();
}

int DialogWindow::getCountdown()
{
  return countdown->currentText().toInt();
}

int DialogWindow::getTimeout()
{
  return timeout->currentText().toInt();

}
