/*
  Relfex 2
  code: Przemysłąw R. Pietraszczyk
  date: 11-07-2021
  licence: GPL v.3
  editor: Atom
*/


#ifndef PATIENT_H
#define PATIENT_H
//#pragma once

//#include <bits/stdc++.h>  // powoduje konflikty
#include <vector>
#include <string>
//#include "precomp.h"
//#include "messages.h"

struct Value
{
    int time_answer;
    int time_falstart;
    int time_timeout;
};


class Patient
{
public:
	Patient();
	~Patient();
  void add(int answer, int falstart, int timeout);
  void get_last(int *answer,int *falstart, int *timeout);
  void get_by_index(int *answer,int *falstart, int *timeout, int idx);
  int size();
  void clear();
  void print();
private:
	//std::string name;
  std::vector <Value> value;



};
#endif
