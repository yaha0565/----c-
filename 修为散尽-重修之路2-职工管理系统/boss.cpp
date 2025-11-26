#include"boss.h"
//老板类实现文件

//构造函数
Boss::Boss(int id, string name, int did) {
	this->m_Id = id;
	this->m_Name = name;
	this->m_DeptId = did;
}

//显示个人信息
void Boss::showInfo() {
	cout << "职工编号：" << this->m_Id
		<< "\t职工姓名：" << this->m_Name
		<< "\t岗位：" << this->getDeptName()
		<< "\t职责：管理公司所有事务" << endl;
}

//获取岗位名称
string Boss::getDeptName() {
	return string("总裁");
}