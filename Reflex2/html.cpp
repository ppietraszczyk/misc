#include <fstream>
#include "html.h"


HTML::HTML(){
    content="";
}
HTML::~HTML(){}

void HTML::doctype()
{
    content+="<!DOCTYPE html>\n";
    //this->setFontWeight(120);

}

void HTML::open_html(QString lang)
{
    content+="<html lang=\""+lang+"\">\n";

}

void HTML::head()
{
    content+="\t<head>\n";
    content+="\t\t<meta http-equiv=\"Content-type\" content=\"text/html; charset=utf-8\">\n";
    content+="\t</head>\n";
}

void HTML::open_body()
{
    content+="\t<body>\n";
}

void HTML::open_table()
{
    content+="\t\t<table align='center'>\n";
}

void HTML::row_name(QString name)
{
    content+="\t\t\t<tr>\n";
    content+="\t\t\t\t<td colspan=\"5\">"+name+"</td>\n";
    content+="\t\t\t</tr>\n";
}

void HTML::row_info()
{
    content+="\t\t\t<tr>\n\t\t\t\t<td style='width:100px;' colspan=\"2\">Lp.</td><td>odpowiedź  </td><td>failstart  </td><td>czas minął</td>\n\t\t\t</tr>\n";
}

void HTML::row_data(QString answer, QString falstart, QString timeout, int n)
{
    QString empty = "";  // FIXME
    QString s = QString::number(n);
    content+="\t\t\t<tr>\n";
    content+="\t\t\t\t<td colspan=\"2\">"+s+"</td><td>"+(answer.size() ? answer: empty)+"</td><td>"+(falstart.size() ? falstart: empty)+"</td><td>"+(timeout.size() ? timeout: empty)+"</td>\n";
    content+="\t\t\t</tr>\n";
}

void HTML::row_sum(int row, bool google)
{
    QString endRow = QString::number(row + 2);
    QString sum_a, sum_b, sum_c;

    if (google) {
        sum_a = "=SUM(C3:C" + endRow + ")";
        sum_b = "=SUM(D3:D" + endRow + ")";
        sum_c = "=SUM(E3:E" + endRow + ")";
    } else {
        sum_a = "=SUMA(C3:C" + endRow + ")";
        sum_b = "=SUMA(D3:D" + endRow + ")";
        sum_c = "=SUMA(E3:E" + endRow + ")";
    }

    content += "\t\t\t<tr>\n";
    content += "\t\t\t\t<td colspan=\"2\">Suma:</td>"
               "<td style=\"font-weight:bold;\">" + sum_a + "</td>"
               "<td style=\"font-weight:bold;\">" + sum_b + "</td>"
               "<td style=\"font-weight:bold;\">" + sum_c + "</td>\n";
    content += "\t\t\t</tr>\n";
}

void HTML::row_average(int row, bool google)
{
    QString endRow = QString::number(row + 2);
    QString av_a, av_b, av_c;

    if (google) {
        av_a = "=AVERAGE(C3:C" + endRow + ")";
        av_b = "=AVERAGE(D3:D" + endRow + ")";
        av_c = "=AVERAGE(E3:E" + endRow + ")";
    } else {
        av_a = "=ŚREDNIA(C3:C" + endRow + ")";
        av_b = "=ŚREDNIA(D3:D" + endRow + ")";
        av_c = "=ŚREDNIA(E3:E" + endRow + ")";
    }

    content += "\t\t\t<tr>\n";
    content += "\t\t\t\t<td colspan=\"2\">Średnia:</td>"
               "<td style=\"font-weight:bold;\">" + av_a + "</td>"
               "<td style=\"font-weight:bold;\">" + av_b + "</td>"
               "<td style=\"font-weight:bold;\">" + av_c + "</td>\n";
    content += "\t\t\t</tr>\n";
}

void HTML::close_table()
{
    content+="\t\t</table>\n";

}

void HTML::close_body()
{
    content+="\t</body>\n";

}

void HTML::close_html()
{
    content+="</html>\n";
}

void HTML::print()
{
    qDebug()<<content;
}

QString HTML::get()
{
  return content;
}

void HTML::hand()
{

  #if WINDOWS
  content+="<tr><td colspan='5' align='center'><p><img src='about.png'></p></td></tr>";
  #elif LINUX
  content+="<tr><td colspan='5' align='center' ><p><img src='./about.png'></p></td></tr>";
  #endif
}

void HTML::row_sum_generic(QString a, QString f, QString t)
{
  content+="\t\t\t<tr>\n";
  content+="\t\t\t\t<td colspan=\"2\">Suma:</td><td><b>"+a+"</b></td><td><b>"+f+"</b></td><td><b>"+t+"</b></td>\n";
  content+="\t\t\t</tr>\n";

}

void HTML::row_average_generic(QString a, QString f, QString t)
{
  content+="\t\t\t<tr>\n";
  content+="\t\t\t\t<td colspan=\"2\">Średnia:</td><td><b>"+a+"</b></td><td><b>"+f+"</b></td><td><b>"+t+"</b></td>\n";
  content+="\t\t\t</tr>\n";

}
/*
void HTML::save(std::string path, std::string filename)
{
    std::ofstream fout;
    fout.open(path+filename);
    fout<<content;
    fout.close();
    std::cout<<"Zapisano w "+path+filename<<std::endl;
}
*/
