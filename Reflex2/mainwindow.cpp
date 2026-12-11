#include <QtWidgets>
//#include <QSound>
#include <QtGamepad/QGamepad>

#include <QDebug>
#include <QLoggingCategory>

#include <QTime>
#include <QDate>

#include <QPainter>
#include <QPrinter>
#include <QPrintDialog>

#include <stdio.h>
#include <unistd.h>  //sleep
#include <stdlib.h>
#include "mainwindow.h"


//! [0]
MainWindow::MainWindow():m_gamepad(0)
{
    QWidget *widget = new QWidget;
    setCentralWidget(widget);
    value = 0;
    access_go=false;
    first=true;
    count=1000;
    access_message = 0;
    #if WINDOWS
    setWindowIcon(QIcon("about.png"));
    #elif LINUX
    //setWindowIcon(QIcon("./about.png"));
    setWindowIcon(QIcon("/opt/pietraszczyk/reflex2/about.png"));
    #endif
    dialogAbout = new DialogAbout();
    messageWindow = new Message(this);
    messageWindow->show();


//! [1]
    //QWidget *topFiller = new QWidget;
    //topFiller->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    infoLabel = new QLabel(tr("<i>Czekam...</i>"));
    //infoLabel->setFrameStyle(QFrame::StyledPanel | QFrame::Sunken);
    //infoLabel->setAlignment(Qt::AlignTop);
    infoLabel->setAlignment(Qt::AlignHCenter);
    //infoLabel->setMinimumHeight(40);
    //QWidget *bottomFiller = new QWidget;
    //bottomFiller->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    showMessage = new QPushButton("Wyświetl Komunikat", this);
    //showMessage->setGeometry(QRect(QPoint(25,25), QSize(100,50)));
    connect(showMessage, &QPushButton::released, this, &MainWindow::button);

    statusProgressBar = new QProgressBar(this);
    statusProgressBar->setTextVisible(true);
    statusProgressBar->setFormat("%p%");
    statusProgressBar->setMaximum(50);
    connect(statusProgressBar, &QProgressBar::valueChanged, this, &MainWindow::progressbar);

    name = new QLineEdit;
    name->setPlaceholderText("Personalia");
    name->setFocus();
    //connect( name, SIGNAL(textEdited(QString &)), this, SLOT(nameEdited(QString &)));


    QVBoxLayout *layout = new QVBoxLayout;
    //layout->setContentsMargins(30, 0,30, 200);
    //layout->addWidget(topFiller);
    layout->addWidget(infoLabel);
    //layout->addWidget(bottomFiller);
    layout->addWidget(showMessage);
    layout->addWidget(statusProgressBar);




    layout->addWidget(name);

    widget->setLayout(layout);

//! [1]

//! [2]
    createActions();
    createMenus();

    //QString message = tr("A context menu is available by right-clicking");
    //statusBar()->showMessage(message);

    setWindowTitle(tr("Reflex 2"));
    setMinimumSize(160, 160);
    resize(480, 320);

    dialogWindow = new DialogWindow();
    connect(dialogWindow, SIGNAL(closing()), this, SLOT(show()));
    //connect(messageWindow, SIGNAL(DeleteOnclse, this, SLOT(messageWindow->closeEvent(QCloseEvent *)));
    //connect(this, SIGNAL(destroyed()), messageWindow, &Message::close());

    QLoggingCategory::setFilterRules(QStringLiteral("qt.gamepad.debug=true"));
    #if WINDOWS
    // myk do wykrycia pada pod windows
    QGamepadManager* manager = QGamepadManager::instance();
    QWindow* window = new QWindow();
    window->show();
    delete window;
    QApplication::processEvents();
    // koniec myku
    //QLoggingCategory::setFilterRules(QStringLiteral("qt.gamepad.debug=true"));
    auto gamepads = manager->connectedGamepads();
    #elif LINUX
    auto gamepads = QGamepadManager::instance()->connectedGamepads();
    #endif
    QString message;
    if (gamepads.isEmpty())
        message = tr("Nie mogę odnaleźć kontrollera");
    else message = tr("Kontroller odnaleziony");

    statusBar()->showMessage(message);

    m_gamepad = new QGamepad(*gamepads.begin(), this);
    connect(m_gamepad, &QGamepad::buttonAChanged, this, &MainWindow::viewMessage);
    connect(m_gamepad, &QGamepad::buttonBChanged, this, &MainWindow::viewMessage);
    connect(m_gamepad, &QGamepad::buttonXChanged, this, &MainWindow::viewMessage);
    connect(m_gamepad, &QGamepad::buttonYChanged, this, &MainWindow::viewMessage);


    play_failstart = new QMediaPlayer;
    QDir dir(".");
    #if WINDOWS
    QString wav(dir.absolutePath());
    wav += "\\wav\\failstart.wav";
    #elif LINUX
    //dir.setCurrent("/opt/pietraszczyk/reflex2");
    dir.setCurrent("/opt/pietraszczyk/reflex2");

    QString wav(dir.absolutePath());
    wav += "/wav/failstart.wav";
    #endif
    play_failstart->setMedia(QUrl::fromLocalFile(wav));
    play_failstart->setVolume(100);


    message_timer = new MessageTimer(infoLabel, showMessage, messageWindow, &patient);

}

MainWindow::~MainWindow()
{
  messageWindow->accept();
  delete m_gamepad;
}

void MainWindow::viewMessage()
{
  char buf[128]={'\0'};

  if(message_timer->getNTime() > -1 && access_message==1)
  {
    access_message = 0;
    message_timer->SetAccessMessage(&access_message);
    QString str("FailStart");
    int u = message_timer->getMSec()%1000;
    sprintf (buf, " %d,%d", message_timer->getMSec()/-1000, u*-1);
    str += buf;
    infoLabel->setText(str);
    messageWindow->view("Failstart");
    play_failstart->play();
    access_go = true;
    showMessage->setEnabled(true);
    qDebug() << "MSEC: " << message_timer->getMSec();
    patient.add(0, message_timer->getMSec()*-1, 0);

  }
  else if (access_message==1)
  {
    access_message = 0;
    message_timer->SetAccessMessage(&access_message);
    QString str("Przycisk Wciśnięty");
    sprintf (buf, " %d,%d", message_timer->getMSec()/1000, message_timer->getMSec()%1000);
    str += buf;
    infoLabel->setText(str);
    messageWindow->view("Przycisk Wciśnięty");
    access_go = true;
    showMessage->setEnabled(true);
    qDebug() << "MSEC: " << message_timer->getMSec();
    patient.add(message_timer->getMSec(), 0, 0);
  }

}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    if(event->key() == Qt::Key_Space)
    {
      viewMessage();
    }
}



void MainWindow::progressbar()
{

  //statusProgressBar->setValue(50);
  printf("Zmiana\n");
//  access_go=true;
  if (access_go){
    message_timer->SetCount(1000);
    message_timer->SetNTime(dialogWindow->getCountdown());
    message_timer->SetTimeout(dialogWindow->getTimeout()*-1);
    access_message=1;
    message_timer->SetAccessMessage(&access_message);
  }
}

void MainWindow::newFile()
{
    infoLabel->setText(tr("Nowe badanie"));
    value = 0;
    access_go = false;
    first = true;
    access_message = 0;
    message_timer->SetAccessMessage(&access_message);
    showMessage->setEnabled(true);
    name->setEnabled(true);
    statusProgressBar->setValue(value);
}

void MainWindow::save()
{
    to_html(false);
}

void MainWindow::save_google()
{
    to_html(true);
}

void MainWindow::print()
{
  HTML html;
  int sum_answer = 0;
  int sum_failstart = 0;
  int sum_timeout = 0;
  int n_average_answer = 0;
  int n_average_failstart = 0;
  int n_average_timeout = 0;

  html.doctype();
  html.open_html("pl-PL");
  html.head();
  html.open_body();
  html.open_table();
  html.row_name(name->text());
  html.row_info();

  int n = patient.size();
  QLocale locale(QLocale::Polish); // Używamy polskiego formatowania

  for (int i = 0; i < n; i++) {
    int a, f, t;
    patient.get_by_index(&a, &f, &t, i);

    if (a != 0) n_average_answer++;
    else if (f != 0) n_average_failstart++;
    else if (t != 0) n_average_timeout++;

    sum_answer += a;
    sum_failstart += f;
    sum_timeout += t;

    QString sa, sf, st;

    // Formatowanie liczb z przecinkiem
    if (a != 0)
      sa = locale.toString(a / 1000.0, 'f', 3);
    else
      sa = "";

    if (f != 0)
      sf = locale.toString(f / 1000.0, 'f', 3);
    else
      sf = "";

    if (t != 0)
      st = locale.toString(t / 1000.0, 'f', 3);
    else
      st = "";

    html.row_data(sa, sf, st, i + 1); // Numeracja od 1
  }


  /*
  for (int i = 0; i < n; i++) {
    int a, f, t;
    patient.get_by_index(&a, &f, &t, i);

    if (a != 0) n_average_answer++;
    else if (f != 0) n_average_failstart++;
    else if (t != 0) n_average_timeout++;

    sum_answer += a;
    sum_failstart += f;
    sum_timeout += t;

    QString sa, sf, st;

    // Formatowanie liczby a z przecinkiem
    if (a != 0)
      sa = locale.toString(a / 1000.0, 'f', 3);
    else
      sa = "";

    // Formatowanie liczby f z przecinkiem
    if (f != 0)
      sf = locale.toString(f / 1000.0, 'f', 3);
    else
      sf = "";

    // Formatowanie liczby t jako całkowita
    if (t != 0)
      st = locale.toString(t / 1000); // Liczba całkowita bez przecinka
      else
        st = "";

    html.row_data(sa, sf, st, i + 1);
  }
*/
  // Sumy ogólne
  QString gen_answer, gen_failstart, gen_timeout;

  if (sum_answer != 0)
    gen_answer = locale.toString(sum_answer / 1000.0, 'f', 3);
  else
    gen_answer = "";

  if (sum_failstart != 0)
    gen_failstart = locale.toString(sum_failstart / 1000.0, 'f', 3);
  else
    gen_failstart = "";

  if (sum_timeout != 0)
    gen_timeout = locale.toString(sum_timeout / 1000.0, 'f', 3);
  else
    gen_timeout = "";

  html.row_sum_generic(gen_answer, gen_failstart, gen_timeout);

  // Średnie
  QString av_answer, av_failstart, av_timeout;

  if (n_average_answer != 0) {
    int avg = sum_answer / n_average_answer;
    av_answer = locale.toString(avg / 1000.0, 'f', 3);
  } else {
    av_answer = "";
  }

  if (n_average_failstart != 0) {
    int avg = sum_failstart / n_average_failstart;
    av_failstart = locale.toString(avg / 1000.0, 'f', 3);
  } else {
    av_failstart = "";
  }

  if (n_average_timeout != 0) {
    int avg = sum_timeout / n_average_timeout;
    av_timeout = locale.toString(avg / 1000.0, 'f', 3);
  } else {
    av_timeout = "";
  }

  html.row_average_generic(av_answer, av_failstart, av_timeout);

  html.hand();
  html.close_table();
  html.close_body();
  html.close_html();

  QTextDocument doc;
  QPrinter p(QPrinter::HighResolution);
  p.setOutputFormat(QPrinter::NativeFormat);
  QPrintDialog printDialog(&p);
  if (printDialog.exec() == QDialog::Accepted) {
    QSizeF paperSize;
    paperSize.setWidth(html.width());
    paperSize.setHeight(html.height());
    doc.setPageSize(paperSize);

    #if defined(Q_OS_WIN)
    doc.setHtml(html.get());
    #elif defined(Q_OS_LINUX)
    doc.setHtml(html.get());
    #endif

    doc.print(&p);
  }
}

/*

void MainWindow::print()
{
    //infoLabel->setText(tr("Invoked <b>File|Print</b>"));
    //patient.print();
    HTML html;
    int sum_answer=0;
    int sum_failstart=0;
    int sum_timeout=0;
    int n_average_answer=0;
    int n_average_failstart=0;
    int n_average_timeout=0;
  	//lineedit1->set_enabled(true);
    html.doctype();
    html.open_html("pl-PL");
    html.head();
    html.open_body();
    html.open_table();
    html.row_name(name->text());
    html.row_info();
  	int n = patient.size();
    for (int i=0; i<n; i++){
  	   int a, f, t;
  		 //patient.get_last(&a, &f, &t);
       patient.get_by_index(&a, &f, &t, i);

       if (a != 0) n_average_answer++;
       else if (f != 0) n_average_failstart++;
       else if (t != 0) n_average_timeout++;

       sum_answer+=a;
       sum_failstart+=f;
       sum_timeout+=t;
       int ha = a/1000;
       int la = a%1000;
       QString sha, sla, shf, slf, sa, sf, st;
       sha.setNum(ha);
       sla.setNum(la);
       //sa.setNum(a);
       sa = sha +","+sla;

       int hf = f/1000;
       int lf = f%1000;
       shf.setNum(hf);
       slf.setNum(lf);
       //sf.setNum(f);
       sf = shf +","+slf;

       st.setNum(t/1000);
       html.row_data(sa, sf, st, i+1);
    }
    QString gen_answer, ha, la;
    ha.setNum(sum_answer/1000);
    la.setNum(sum_answer%1000);
    gen_answer = ha +"," + la;

    QString gen_failstart, hf, lf;
    hf.setNum(sum_failstart/1000);
    lf.setNum(sum_failstart%1000);
    gen_failstart = hf +"," + lf;

    QString gen_timeout;
    //hf.setNum(sum_failstart/1000);
    //lf.setNum(sum_failstart%1000);
    gen_timeout.setNum(sum_timeout/1000);

    html.row_sum_generic(gen_answer, gen_failstart, gen_timeout);

    QString av_answer;
    if (n_average_answer != 0){
      ha.setNum(sum_answer/n_average_answer/1000);
      la.setNum(sum_answer/n_average_answer%1000);
      av_answer = ha +"," + la;
    }
    else av_answer = "";

    QString av_failstart;
    if (n_average_failstart != 0){
      hf.setNum(sum_failstart/n_average_failstart/1000);
      lf.setNum(sum_failstart/n_average_failstart%1000);
      av_failstart = hf +"," + lf;
    }
    else av_failstart = "";

    QString av_timeout, ht, lt;
    if (n_average_timeout != 0){
      ht.setNum(sum_timeout/n_average_timeout/1000);
      lt.setNum(sum_timeout/n_average_timeout%1000);
      av_timeout = ht + "," + lt;
    }
    else av_timeout = "";

    html.row_average_generic(av_answer, av_failstart, av_timeout);

    html.hand();
  //  html.row_sum(n);
    html.close_table();
    html.close_body();
    html.close_html();


    QTextDocument doc;

    QPrinter p(QPrinter::HighResolution);
    p.setOutputFormat(QPrinter::NativeFormat);
    QPrintDialog printDialog(&p);
    if (printDialog.exec() == QDialog::Accepted) {
      QSizeF paperSize;
      paperSize.setWidth(html.width());
      paperSize.setHeight(html.height());
      doc.setPageSize(paperSize);
      #if WINDOWS
      doc.setHtml(html.get());
      //doc.setHtml(html.get()+"<p align='center'><img src='about.png'></p>");
      #elif LINUX
      //doc.setHtml(html.get()+"<p align='center'><img src='./about.png'></p>");
      doc.setHtml(html.get());
      #endif
      //doc.setDocumentMargin(4);  // default 4
      //doc.setIndentWidth(40);  // default 40
      doc.print(&p);
    }

}
*/



void MainWindow::preference()
{
  dialogWindow->show();
}

void MainWindow::about()
{
    dialogAbout->show();
}

void MainWindow::aboutQt()
{
    infoLabel->setText(tr("Invoked <b>Help|About Qt</b>"));
}

void MainWindow::button()
{
    //if (access_go){
      //sec_go=true;
      if (first) {
        cycles=dialogWindow->getCycles();
        statusProgressBar->setMaximum(cycles*10);
        name->setEnabled(false);
        patient.clear();
        first=false;
      }
      qDebug() << "cycles: "<<cycles<<"access_message: "<<access_message;
      if (access_message==0){
        if (cycles-->0){
          //qDebug() << "GetTimeout: "<< dialogWindow->getTimeout();
          message_timer->Reset(dialogWindow->getCountdown()*-1000);
          qDebug() << "FIRST: "<<first;
          value += 10;
          infoLabel->setText(tr("Zaczynamy !"));
          showMessage->setEnabled(false);
          access_message = 1;
          access_go = true;
          statusProgressBar->setValue(value);
        }
      }
  //  }
}

//! [4]
void MainWindow::createActions()
{
//! [5]
    newAct = new QAction(tr("&Nowy"), this);
    newAct->setShortcuts(QKeySequence::New);
    newAct->setStatusTip(tr("Tworzy nowe badanie"));
    connect(newAct, &QAction::triggered, this, &MainWindow::newFile);
//! [4]


    saveAct = new QAction(tr("&Zapsz Libre"), this);
    saveAct->setShortcuts(QKeySequence::Save);
    saveAct->setStatusTip(tr("Zapisuje badanie na dysku w formacie zgodnym z Libre Office"));
    connect(saveAct, &QAction::triggered, this, &MainWindow::save);

    saveGoogleAct = new QAction(tr("Zapsz Google"), this);
    //saveGooleAct->setShortcuts(QKeySequence::Save);
    saveGoogleAct->setStatusTip(tr("Zapisuje badanie na dysku w formacie zgodnym z Dokumentami Google"));
    connect(saveGoogleAct, &QAction::triggered, this, &MainWindow::save_google);


    printAct = new QAction(tr("&Drukuj"), this);
    printAct->setShortcuts(QKeySequence::Print);
    printAct->setStatusTip(tr("Drukuje dokument"));
    connect(printAct, &QAction::triggered, this, &MainWindow::print);

    exitAct = new QAction(tr("&Wyjdź"), this);
    exitAct->setShortcuts(QKeySequence::Quit);
    exitAct->setStatusTip(tr("Wyjście z applikacji"));
    connect(exitAct, &QAction::triggered, this, &QWidget::close);

    prefAct = new QAction(tr("Preferencje"), this);
    exitAct->setStatusTip(tr("Preferencje aplikacji"));
    connect(prefAct, &QAction::triggered, this, &MainWindow::preference);



    aboutAct = new QAction(tr("O Programie"), this);
    aboutAct->setStatusTip(tr("Wyświetla inforacje o aplikacji"));
    connect(aboutAct, &QAction::triggered, this, &MainWindow::about);

    aboutQtAct = new QAction(tr("O bibliotece &Qt"), this);
    aboutQtAct->setStatusTip(tr("Wyświetla informacje o bibliotece Qt"));
    connect(aboutQtAct, &QAction::triggered, qApp, &QApplication::aboutQt);
    connect(aboutQtAct, &QAction::triggered, this, &MainWindow::aboutQt);



}
//! [7]

//! [8]
void MainWindow::createMenus()
{
//! [9] //! [10]
    fileMenu = menuBar()->addMenu(tr("&Plik"));
    fileMenu->addAction(newAct);
    fileMenu->addAction(saveAct);
    fileMenu->addAction(saveGoogleAct);
    fileMenu->addAction(printAct);
//! [11]
    fileMenu->addSeparator();
//! [11]
    fileMenu->addAction(exitAct);

    optionMenu = menuBar()->addMenu(tr("&Opcje"));

    optionMenu->addAction(prefAct);
    /*
    editMenu->addAction(redoAct);
    editMenu->addSeparator();
    editMenu->addAction(cutAct);
    editMenu->addAction(copyAct);
    editMenu->addAction(pasteAct
      */
    optionMenu->addSeparator();

    helpMenu = menuBar()->addMenu(tr("Pomoc"));
    helpMenu->addAction(aboutAct);
    helpMenu->addAction(aboutQtAct);
//! [8]


}

void MainWindow::to_html(bool google)
{
  HTML html;
  html.doctype();
  html.open_html("pl-PL");
  html.head();
  html.open_body();
  html.open_table();
  html.row_name(name->text());
  html.row_info();

  int n = patient.size();
  for (int i = 0; i < n; i++) {
    int a, f, t;
    patient.get_by_index(&a, &f, &t, i);

    QString sa, sf, st;

    // Obsługa wartości a (część całkowita + przecinek + część dziesiętna)
    if (a != 0) {
      QLocale locale(QLocale::Polish); // lub inna lokalizacja
      sa = locale.toString(a / 1000.0, 'f', 3); // np. 1234 -> "1,234"
    } else {
      sa = "";
    }

    // Obsługa wartości f (analogicznie)
    if (f != 0) {
      QLocale locale(QLocale::Polish);
      sf = locale.toString(f / 1000.0, 'f', 3); // np. 5678 -> "5,678"
    } else {
      sf = "";
    }

    // Obsługa wartości t (jeśli to liczba całkowita)
    if (t != 0) {
      st = QString::number(t / 1000); // np. 1234 -> "1"
    } else {
      st = "";
    }

    html.row_data(sa, sf, st, i + 1);
  }

  html.row_sum(n, google);
  html.row_average(n, google);

  html.close_table();
  html.close_body();
  html.close_html();

  html.print();

  // Zapis do pliku
  QString path;
  char *HOME = getenv("HOME");
  if (!HOME) {
    QMessageBox::critical(this, "Błąd", "Brak zmiennej środowiskowej HOME!");
    return;
  }

  QDate cdate = QDate::currentDate();
  QTime ctime = QTime::currentTime();

  QString stringhome(HOME);
  QString slash = QDir::separator(); // ujednolicone średniki na Windows i Linux

  #if defined(Q_OS_WIN)
  path = stringhome + slash + name->text() + "-" + cdate.toString("yyyy-MM-dd")
  + ".html";
  #else
  path = stringhome + slash + name->text() + "-" + cdate.toString("yyyy-MM-dd")
  + "-" + ctime.toString("hh-mm-ss") + ".html";
  #endif

  QString fileName = QFileDialog::getSaveFileName(this,
                                                  tr("Zapisz plik HTML"), path,
                                                  tr("Pliki HTML (*.html);;Wszystkie pliki (*)"));

  if (fileName.isEmpty())
    return;

  QFile file(fileName);
  if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
    QMessageBox::information(this, tr("Nie można otworzyć pliku"),
                             file.errorString());
    return;
  }

  QTextStream out(&file);
  out.setCodec("UTF-8");
  out << html.get();
  file.close();
}












/*
//! [12]
void MainWindow::to_html(bool google)
{
	HTML html;
	//lineedit1->set_enabled(true);
  html.doctype();
  html.open_html("pl-PL");
  html.head();
  html.open_body();
  html.open_table();
  html.row_name(name->text());
  html.row_info();
	int n = patient.size();
  for (int i=0; i<n; i++){
	   int a, f, t;
		 //patient.get_last(&a, &f, &t);
     patient.get_by_index(&a, &f, &t, i);

     QString sha, sla, shf, slf, sa, sf, st;

     if (a != 0){
       int ha = a/1000;
       int la = a%1000;
       sha.setNum(ha);
       sla.setNum(la);
     //sa.setNum(a);
      sa = sha +","+sla;
      }
      else sa ="";

    if (f != 0){
     int hf = f/1000;
     int lf = f%1000;
     shf.setNum(hf);
     slf.setNum(lf);
     //sf.setNum(f);
     sf = shf +","+slf;
    }
    else sf = "";

    if (t != 0) {
     st.setNum(t/1000);
   }
   else st = "";

     html.row_data(sa, sf, st, i+1);
  }
  html.row_sum(n, google);
  html.row_average(n, google);
  //html.hand();
  html.close_table();
  html.close_body();
  html.close_html();

  html.print();

  #if WINDOWS
	char * HOME = "HOMEPATH";
  QString slash("\\");
	#elif LINUX
	char * HOME = "HOME";
  QString slash("/");
	#endif
	if (!getenv(HOME)) {
		printf ("Brak zmiennych srodowiskowych HOME !");
		exit (1);
	}
  QString path;
  char *home;
  home=(char*)malloc(strlen(getenv(HOME))+1);
  strcpy(home, getenv(HOME));

  QDate cdate = QDate::currentDate();
  QTime ctime = QTime::currentTime();

  qDebug() << "DATE: " << cdate.toString();
  qDebug() << "Time: " << ctime.toString();

  QString stringhome(home);
  #if WINDOWS
  path = stringhome+slash+name->text()+"-"+cdate.toString()+".html";
  #elif LINUX
  path = stringhome+slash+name->text()+"-"+cdate.toString()+"-"+ctime.toString()+".html";
  #endif
//	qDebug << path;

  QString fileName = QFileDialog::getSaveFileName(this,
    tr("Save html"), path,
    tr("Html (*.html);;All File (*)"));
  free(home);
  if (fileName.isEmpty())
    return;
  else {
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly)){
      QMessageBox::information(this, tr("Unable to open file"),
        file.errorString());
      return;
    }
    //QDataStream
    QTextStream out(&file);
    out.setCodec("UTF-8");
    out << html.get();

    file.close();
  }
}
*/
