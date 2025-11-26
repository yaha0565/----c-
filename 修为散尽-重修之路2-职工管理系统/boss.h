#pragma once
//老板类

#include<iostream>

#include"worker.h"
using namespace std;

class Boss :public Worker {

public:
	//构造函数
	Boss(int id, string name, int did);

	//显示个人信息
	void showInfo();

	//获取岗位名称
	string getDeptName();

};
