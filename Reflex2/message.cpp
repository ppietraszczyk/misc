#include "message.h"

Message::Message(QWidget *parent):
    QDialog(parent)
//    QWidget(parent)

{
    this->setModal(false);
    // Dummy UI
    layout = new QVBoxLayout(this);
    ///QHBoxLayout *horizontal = new QHBoxLayout(this);

    //QString url = R"(./about.png)";
    //QPixmap img(url);
    label = new QLabel(this);
    //p->setPixmap(img);
    label= new QLabel("Reflex 2", this);
    label->setAlignment(Qt::AlignHCenter);

    label->setStyleSheet("font: 40pt;");

    layout->addWidget(label);

    connect(parent, SIGNAL(destroyed()), this, SLOT(close()));

    //connect(ok, SIGNAL(clicked()), this, SLOT(close()));


}

Message::~Message() { }
/*
void Message::closeEvent(QCloseEvent *event)
{
    emit closing();
    event->accept();
}
*/
void Message::close()
{
  QWidget::close();
}

void Message::view(QString s)
{
  label->setText(s);
}
