#pragma once
//普通员工文件

#include<iostream>

#include"worker.h"
using namespace std;

class Employee :public Worker {

public:
	//构造函数
	Employee(int id, string name, int did);

	//显示个人信息
	void showInfo();

	//获取岗位名称
	string getDeptName();

};