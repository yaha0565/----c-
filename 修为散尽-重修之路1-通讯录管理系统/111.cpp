#include<iostream>
#include<string>

using namespace std;

#define MAX 1000 //最大联系人数量

//struct Person {
//	string m_Name;
//	int m_Sex; //1男 2女
//	int m_Age;
//	string m_Phone;//电话号码
//	string m_Addr;//地址 
//}personArray[MAX];

struct Addressbooks { 
	struct Person {
		string m_Name;
		int m_Sex; //1男 2女
		int m_Age;
		string m_Phone;//电话号码
		string m_Addr;//地址 
	}personArray[MAX]; //通讯录中的联系人数组
	int m_Size; //通讯录中当前人员的个数
};

//1.添加联系人
void AddPerson(Addressbooks* abs) {
	if (abs->m_Size == MAX) {
		cout << "通讯录已满，无法添加！" << endl;
		return;
	}
	else {
		//添加具体联系人
		string name;
		cout << "请输入姓名：" << endl;
		cin >> name;
		abs->personArray[abs->m_Size].m_Name = name;//姓名
		
		int sex = 0;
		cout << "请输入性别：" << endl;
		cout << "1.男" << endl;
		cout << "2.女" << endl;
		while (1) {
			cin >> sex;
			if (sex == 1 || sex == 2) {
				abs->personArray[abs->m_Size].m_Sex = sex;//性别
				break;
			}
			else {
				cout << "输入有误，请重新输入性别：" << endl;
			}
		}

		int age = 0;
		cout << "请输入年龄：" << endl;
		cin >> age;
		abs->personArray[abs->m_Size].m_Age = age;//年龄

		string phone;
		cout << "请输入电话号码：" << endl;
		cin >> phone;
		abs->personArray[abs->m_Size].m_Phone = phone;//电话号码

		string addr;
		cout << "请输入地址：" << endl;
		cin >> addr;
		abs->personArray[abs->m_Size].m_Addr = addr;//地址

		abs->m_Size++;//人数加1
		cout << "添加成功！" << endl;

		system("pause");
		system("cls");//清屏
	}
}

//2.显示联系人
void XianShi(Addressbooks* abs) {
	if (abs->m_Size == 0) {
		cout << "通讯录为空！" << endl;
	}
	else {
		cout << "姓名\t性别\t年龄\t电话\t\t地址" << endl;
		for (int i = 0; i < abs->m_Size; i++) {
			cout << abs->personArray[i].m_Name << "\t";
			cout << (abs->personArray[i].m_Sex == 1 ? "男" : "女") << "\t";
			cout << abs->personArray[i].m_Age << "\t";
			cout << abs->personArray[i].m_Phone << "\t";
			cout << abs->personArray[i].m_Addr << endl;
		}

	}
	system("pause");
	system("cls");//清屏

}

//检测联系人是否存在，存在返回下标，不存在返回-1
int IsExist(Addressbooks* abs, string name) {
	for (int i = 0; i < abs->m_Size; i++) {
		if (abs->personArray[i].m_Name == name) {
			return i; //返回下标
		}
	}
	return -1; //不存在
}

//3.删除联系人
void Del(Addressbooks* abs) {
	cout << "输入要删除的联系人姓名：" << endl;
	string name;
	cin >> name;
	int ret = IsExist(abs, name);
	if (ret != -1) {
		//找到联系人
		for (int i = ret; i < abs->m_Size; i++) {
			abs->personArray[i] = abs->personArray[i + 1];

		}
		abs->m_Size--;//人数减1
		cout << "删除成功！" << endl;
	}
	else {
		cout << "查无此人！" << endl;
	}
	system("pause");
	system("cls");//清屏
}

//4.查找联系人
void Cha(Addressbooks* abs) {
	cout << "想要查找的联系人姓名：" << endl;
	string name;
	cin >> name;
	int ret = IsExist(abs, name);
	if (ret != -1) {
		//找到联系人
		cout << "姓名\t性别\t年龄\t电话\t\t地址" << endl;
		cout << abs->personArray[ret].m_Name << "\t";
		cout << (abs->personArray[ret].m_Sex == 1 ? "男" : "女") << "\t";
		cout << abs->personArray[ret].m_Age << "\t";
		cout << abs->personArray[ret].m_Phone << "\t";
		cout << abs->personArray[ret].m_Addr << endl;

	}
	else {
		cout << "查无此人！" << endl;
	}
	system("pause");
	system("cls");//清屏
}

//5.修改联系人
void Xui(Addressbooks* abs) {
	cout << "输入要修改的联系人姓名：" << endl;
	string name;
	cin >> name;
	int ret = IsExist(abs, name);
	if (ret != -1) {
		//找到联系人
		string name;
		cout << "请输入姓名：" << endl;
		cin >> name;
		abs->personArray[abs->m_Size].m_Name = name;//姓名

		int sex = 0;
		cout << "请输入性别：" << endl;
		cout << "1.男" << endl;
		cout << "2.女" << endl;
		while (1) {
			cin >> sex;
			if (sex == 1 || sex == 2) {
				abs->personArray[abs->m_Size].m_Sex = sex;//性别
				break;
			}
			else {
				cout << "输入有误，请重新输入性别：" << endl;
			}
		}
		int age = 0;
		cout << "请输入年龄：" << endl;
		cin >> age;
		abs->personArray[abs->m_Size].m_Age = age;//年龄

		string phone;
		cout << "请输入电话号码：" << endl;
		cin >> phone;
		abs->personArray[abs->m_Size].m_Phone = phone;//电话号码

		string addr;
		cout << "请输入地址：" << endl;
		cin >> addr;
		abs->personArray[abs->m_Size].m_Addr = addr;//地址
	}
	else {
		cout << "查无此人！" << endl;
	}
	system("pause");
	system("cls");//清屏
}

//6.清空联系人
void KongKongKong(Addressbooks* abs) {
	abs->m_Size = 0;
	cout << "通讯录已清空！" << endl;
	system("pause");
	system("cls");//清屏
}

//菜单
void ShowMenu() {
	cout << "**********菜单**********" << endl;
	cout << "1.添加联系人" << endl;
	cout << "2.显示联系人" << endl;
	cout << "3.删除联系人" << endl;
	cout << "4.查找联系人" << endl;
	cout << "5.修改联系人" << endl;
	cout << "6.清空联系人" << endl;
	cout << "0.退出联系人" << endl;
	cout << "***********************" << endl;
}



int main() {

	Addressbooks abs; //创建通讯录对象
	abs.m_Size = 0; //初始化通讯录人数为0


	int xuan=0;
	
	while (1) {
		ShowMenu();
		cin >> xuan;
		switch (xuan) {
		case 1:
			cout << "添加联系人" << endl;
			AddPerson(&abs);//传地址
			break;
		case 2:
			cout << "显示联系人" << endl;
			XianShi(&abs);
			break;
		case 3:
			cout << "删除联系人" << endl;
			Del(&abs);
			break;
		case 4:
			cout << "查找联系人" << endl;
			Cha(&abs);
			break;
		case 5:
			cout << "修改联系人" << endl;
			Xui(&abs);
			break;
		case 6:
			cout << "清空联系人" << endl;
			KongKongKong(&abs);
			break;
		case 0:
			cout << "退出联系人" << endl;
			system("pause");
			return 0;
			break;
		default:
			break; 
		}
		
	}

	system("pause");

	return 0;
}