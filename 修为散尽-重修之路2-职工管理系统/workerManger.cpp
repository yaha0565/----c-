#include"workerManger.h"


WorkerManger::WorkerManger()
{
	//文件不存在

	ifstream ifs;
	ifs.open(FILENAME, ios::in);

	if (!ifs.is_open()) {
		//cout << "文件不存在" << endl;
		//初始化属性
		//初始化职工人数
		this->m_EmpNum = 0;
		//初始化文件是否为空
		this->m_FileIsEmpty = true;
		ifs.close();
		return;
	}

	//文件存在但为空
	char ch;
	ifs >> ch;
	if (ifs.eof()) {
		//cout << "文件为空" << endl;
		//初始化属性
		//初始化职工人数
		this->m_EmpNum = 0;
		//初始化文件是否为空
		this->m_FileIsEmpty = true;
		ifs.close();
		return;
	}


	//文件存在且不为空
	int num = this->get_EmpNum();
	//cout << "职工人数为：" << num << endl;
	this->m_EmpNum = num;

	this->m_EmpArray = new Worker * [this->m_EmpNum];//开辟数组空间，大小为职工人数
	this->init_Emp();//初始化职工信息



}


void WorkerManger::Show_Menu() {
	cout << "********************************************" << endl;
	cout << "*********  欢迎使用职工管理系统！ **********" << endl;
	cout << "*************  0.退出管理程序  *************" << endl;
	cout << "*************  1.增加职工信息  *************" << endl;
	cout << "*************  2.显示职工信息  *************" << endl;
	cout << "*************  3.删除离职职工  *************" << endl;
	cout << "*************  4.修改职工信息  *************" << endl;
	cout << "*************  5.查找职工信息  *************" << endl;
	cout << "*************  6.按照编号排序  *************" << endl;
	cout << "*************  7.清空所有文档  *************" << endl;
	cout << "********************************************" << endl;
	cout << endl;
}

void WorkerManger::Exit_System() {
	cout << "欢迎下次使用！" << endl;
	system("pause");
	exit(0);
}

void WorkerManger::Add_Emp() {

	cout << "请输入添加职工的数量" << endl;

	int addNum = 0;//记录添加职工的数量

	cin >> addNum;

	if(addNum>0){

		//添加
		//计算添加新空间大小
		int newSize = this->m_EmpNum + addNum;//新空间大小=原来空间大小+新增职工数量

		//开辟新空间
		Worker ** newSpace =new Worker* [newSize];

		//将原来空间下的数据拷贝到新空间中
		if (this->m_EmpArray != NULL) {
			for (int i = 0; i < this->m_EmpNum; i++) {
				newSpace[i] = this->m_EmpArray[i];
			}
		}

		//批量添加新数据
		for (int i = 0; i < addNum; i++) {
			int id;
			string name;
			int dSelect;

			cout << "请输入第 " << i + 1 << " 个新职工的编号：" << endl;
			cin >> id;
			cout << "请输入第 " << i + 1 << " 个新职工的姓名：" << endl;
			cin >> name;
			cout << "请输入该新职工的岗位：" << endl;
			cout << "1.普通职工" << endl;
			cout << "2.经理" << endl;
			cout << "3.老板" << endl;
			cin >> dSelect;

			Worker* worker = NULL;
			switch (dSelect) {
			case 1://普通职工
				worker = new Employee(id, name, 1);
				break;
			case 2://经理
				worker = new Manager(id, name, 2);
				break;
			case 3://老板
				worker = new Boss(id, name, 3);
				break;
			default:
				break;
			}
			//将创建的职工对象，保存到数组中
			newSpace[this->m_EmpNum + i] = worker;

		}

		//释放原来空间
		delete[] this->m_EmpArray;

		//更改新空间的指向
		this->m_EmpArray = newSpace;

		//更新职工人数
		this->m_EmpNum = newSize;

		//更新文件不为空的标志
		this->m_FileIsEmpty = false;

		//提示添加成功
		cout << "成功添加 " << addNum << " 名新职工！" << endl;
		
		//保存文件
		this->Save();
	}
	else {
		cout << "输入有误" << endl;
				
	}

	//按任意键继续
	system("pause");
	system("cls");
}//还需要做输入验证，比如职工编号不能重复等

void WorkerManger::Save() {
	ofstream ofs;
	ofs.open(FILENAME, ios::out);

	for (int i = 0; i < this->m_EmpNum; i++) {
		ofs << this->m_EmpArray[i]->m_Id << " "
			<< this->m_EmpArray[i]->m_Name << " "
			<< this->m_EmpArray[i]->m_DeptId << endl;
	}

	ofs.close();

}

int WorkerManger::get_EmpNum() {
	
	ifstream ifs;
	ifs.open(FILENAME, ios::in);

	int id;
	string name;
	int did;

	int num = 0;//记录职工人数
	while (ifs >> id && ifs >> name && ifs >> did) {


		num++;
	}

	return num;
}

void WorkerManger::init_Emp() {

	ifstream ifs;
	ifs.open(FILENAME, ios::in);

	int id;
	string name;
	int did;

	int index = 0;
	while (ifs >> id && ifs >> name && ifs >> did) {

		Worker* worker = NULL;

		if(did==1){//普通职工
			worker = new Employee(id, name, did);
		}
		else if (did == 2) {//经理
			worker = new Manager(id, name, did);
		}
		else {//老板
			worker = new Boss(id, name, did);
		}
		this->m_EmpArray[index] = worker;
		index++;
	}

	//关闭文件
	ifs.close();
}

void WorkerManger::Show_Emp() {

	//判断文件是否为空
	if (this->m_FileIsEmpty) {
		cout << "文件不存在或记录为空！" << endl;
	}
	else {
		for (int i = 0; i < m_EmpNum; i++) {
			//利用多态调用接口
			this->m_EmpArray[i]->showInfo();
		}
	}
	//按任意键继续
	system("pause");
	//清屏
	system("cls");

}

void WorkerManger::Del_Emp() {

	if (this->m_FileIsEmpty) {
		cout << "文件不存在或记录为空，无法删除！" << endl;
		
	}
	else {
		
		//删除职工
		cout << "请输入想要删除职工的编号：" << endl;
		int id = 0;
		cin >> id;

		int index = this->IsExist(id);
		
		if (index != -1) {//找到该职工

			//数据前移
			for (int i = index; i < this->m_EmpNum-1; i++) {
				
				this->m_EmpArray[i] = this->m_EmpArray[i + 1];

			}
			this->m_EmpNum--;//更新职工人数
			//保存文件
			this->Save();

			cout << "删除成功！" << endl;
		}
		else {
			cout << "该职工不存在！" << endl;
		}

	}

	system("pause");
	system("cls");
	
}

int WorkerManger::IsExist(int id) {

	int index = -1;

	for (int i = 0; i < this->m_EmpNum; i++) {
		if (this->m_EmpArray[i]->m_Id == id) {
			
			//找到该职工
			index = i;

			break;

		}
	}

	return index;
}

void WorkerManger::Mod_Emp() {

	if (this->m_FileIsEmpty) {
		cout << "文件不存在或记录为空，无法修改！" << endl;

	}
	else {

		cout << "请输入想要修改职工的编号：" << endl;
		int id = 0;
		cin >> id;

		int ret = this->IsExist(id);
		if (ret != -1) {

			delete this->m_EmpArray[ret];

			int newId = 0;
			string newName = "";
			int dSelect = 0;

			cout << "查到该职工，请输入新的职工号：" << endl;
			cin >> newId;
			cout << "请输入新的职工姓名：" << endl;
			cin >> newName;
			cout << "请输入该职工的新岗位：" << endl;
			cout << "1.普通职工" << endl;
			cout << "2.经理" << endl;
			cout << "3.老板" << endl;
			cin >> dSelect;

			Worker* worker = NULL;
			switch (dSelect) {

			case 1://普通职工
				worker = new Employee(newId, newName, 1);
				break;
			case 2://经理
				worker = new Manager(newId, newName, 2);
				break;
			case 3://老板
				worker = new Boss(newId, newName, 3);
				break;
			default:
				break;

			}

			//更新数组
			this->m_EmpArray[ret] = worker;

			cout << "修改成功！" << endl;

			//保存文件
			this->Save();

		}
		else {
			cout << "该职工不存在！" << endl;
		}

	}

	system("pause");
	system("cls");

}

void WorkerManger::Find_Emp() {

	if (this->m_FileIsEmpty) {
		cout << "文件不存在或记录为空，无法查询！" << endl;

	}
	else {

		cout << "请输入查询方式：" << endl;
		cout << "1.按职工编号查询" << endl;
		cout << "2.按职工姓名查询" << endl;

		int select = 0;
		cin >> select;

		if (select == 1) {//按编号查询
			int id;
			cout << "请输入职工编号：" << endl;
			cin >> id;

			int ret = this->IsExist(id);
			if (ret != -1) {
				//找到职工
				cout << "查找成功，职工信息如下：" << endl;
				this->m_EmpArray[ret]->showInfo();
			}
			else {
				cout << "查无此人！" << endl;
			}

		}
		else if (select == 2) {//按姓名查询
			
			string name;
			cout << "请输入职工姓名：" << endl;
			cin >> name;

			bool flag = false;//查找标志

			for (int i = 0; i < m_EmpNum; i++) {
				
				if (m_EmpArray[i]->m_Name == name) {

					cout << "查找成功，职工信息如下：" << endl;
					m_EmpArray[i]->showInfo();

					flag = true;

				}
			}

			if(flag==false){
				cout << "查无此人！" << endl;
			}

		}
		else {
			cout << "输入选项有误，请重新选择！" << endl;
		}
	}
	system("pause");
	system("cls");
}

void WorkerManger::Sort_Emp() {

	if (this->m_FileIsEmpty) {
		cout << "文件不存在或记录为空，无法排序！" << endl;
		system("pause");
		system("cls");
	}
	else {

		cout << "请选择排序方式：" << endl;
		cout << "1.按职工编号升序排序" << endl;
		cout << "2.按职工编号降序排序" << endl;

		int select = 0;
		cin >> select;

		for (int i = 0; i < m_EmpNum; i++)
		{
			int minOrMax = i;
			for (int j = i + 1; j < m_EmpNum; j++)
			{
				if (select == 1) //升序
				{
					if (m_EmpArray[minOrMax]->m_Id > m_EmpArray[j]->m_Id)
					{
						minOrMax = j;
					}
				}
				else  //降序
				{
					if (m_EmpArray[minOrMax]->m_Id < m_EmpArray[j]->m_Id)
					{
						minOrMax = j;
					}
				}
			}

			if (i != minOrMax)
			{
				Worker* temp = m_EmpArray[i];
				m_EmpArray[i] = m_EmpArray[minOrMax];
				m_EmpArray[minOrMax] = temp;
			}

		}

		cout << "排序成功,排序后结果为：" << endl;
		this->Save();
		this->Show_Emp();
	

	}

}

void WorkerManger::Clean_File() {

	cout << "确认清空？" << endl;
	cout << "1.确认" << endl;
	cout << "2.取消" << endl;

	int select = 0;
	cin >> select;

	if (select == 1) {

		//清空文件
		ofstream ofs(FILENAME, ios::trunc);//删除文件后重新创建
		ofs.close();
		
		if (this->m_EmpArray != NULL) {

			//释放堆区数据
			for (int i = 0; i < this->m_EmpNum; i++) {
				delete this->m_EmpArray[i];
				this->m_EmpArray[i] = NULL;
			}

			//释放数组指针
			delete[] this->m_EmpArray;
			this->m_EmpArray = NULL;
			this->m_EmpNum = 0;
			this->m_FileIsEmpty = true;

		}

		cout << "清空成功！" << endl;

	}

	system("pause");
	system("cls");

}

WorkerManger::~WorkerManger()
{
	if (this->m_EmpArray != NULL)
	{
		delete[] this->m_EmpArray;
		this->m_EmpArray = NULL;
	}

}