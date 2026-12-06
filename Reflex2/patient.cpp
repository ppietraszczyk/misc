#include <iostream>
#include "patient.h"


Patient::Patient(){}
Patient::~Patient(){
    value.clear();
}

void Patient::add(int answer, int falstart, int timeout){
    Value v;
    v.time_answer=answer;
    v.time_falstart=falstart;
    v.time_timeout=timeout;
    value.push_back(v);
    //value.insert(value.begin(), v);

}

void Patient::get_last(int *answer, int *falstart, int *timeout){
    Value v = value[value.size()-1];
    *answer=v.time_answer;
    *falstart=v.time_falstart;
    *timeout=v.time_timeout;
    value.pop_back();

}

void Patient::get_by_index(int *answer,int *falstart, int *timeout, int idx)\
{
  *answer=value[idx].time_answer;
  *falstart=value[idx].time_falstart;
  *timeout=value[idx].time_timeout;
}

void Patient::print()
{
  int s = value.size();
  //std::vector<int>::size_type s = value.size();

  for (int i=0; i<s; i++){
    std::cout << "answer " << value[i].time_answer;
    std::cout << "    falstart " << value[i].time_falstart;
    std::cout << "    timeout " << value[i].time_timeout << std::endl;


  }
}
void Patient::clear(){
    value.clear();
}

int Patient::size()
{
    return value.size();
}
