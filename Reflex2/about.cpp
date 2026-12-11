#include <QDebug>
#include <QDir>
#include "about.h"

DialogAbout::DialogAbout(QWidget *parent):
    QDialog(parent)
//    QWidget(parent)

{
    this->setModal(true);
    // Dummy UI
    QVBoxLayout *layout = new QVBoxLayout(this);
    ///QHBoxLayout *horizontal = new QHBoxLayout(this);

    QDir dir(".");
    QString url;
    //QString url(dir.absolutePath());
    #if WINDOWS
    //url += "\about.png";
    url = R"(about.png)";
    #elif LINUX
    //dir.setCurrent("/opt/pietraszczyk/reflex2");
    dir.setCurrent("/opt/pietraszczyk/reflex2");

    url=dir.currentPath();
    url += "/about.png";
    //QString url = R"(./about.png)";
    #endif
    QPixmap img(url);
    QLabel *p = new QLabel(this);
    p->setPixmap(img);
    QLabel *l0 = new QLabel("Reflex 2 - 20261211-0", this);
    QLabel *l1 = new QLabel("Lipiec 2021", this);
    QLabel *l2 = new QLabel("Przemysław R. Pietraszczyk", this);
    QLabel *l3 = new QLabel("Licencja: GPL", this);
    QLabel *l4 = new QLabel("Aplikacja badająca\nzdolności motoryczne", this);

    qDebug() << "ABOUT URL: "<< url;

    p->setAlignment(Qt::AlignHCenter);

    l0->setAlignment(Qt::AlignHCenter);
    l1->setAlignment(Qt::AlignHCenter);
    l2->setAlignment(Qt::AlignHCenter);
    l3->setAlignment(Qt::AlignHCenter);
    l4->setAlignment(Qt::AlignHCenter);


    //horizontal->addWidget(p);
    layout->addWidget(p);
    layout->addSpacing(12);
    layout->addWidget(l0);
    layout->addSpacing(12);
    layout->addWidget(l4);
    layout->addSpacing(24);
    layout->addWidget(l1);
    layout->addWidget(l2);
    layout->addSpacing(12);
    layout->addWidget(l3);
  //  horizontal->addWidget(layout);

    QPushButton *ok = new QPushButton("OK", this);
    //ok->setGeometry(QRect(QPoint(25,25), QSize(100,50)));
    layout->addWidget(ok);

    connect(ok, SIGNAL(clicked()), this, SLOT(close()));


}

DialogAbout::~DialogAbout() { }

void DialogAbout::closeEvent(QCloseEvent *event)
{
    emit closing();
    event->accept();
}
