#include <iostream>
#include <string>

#include "workerManager.h"

#include "worker.h"
#include "employee.h"
#include "manager.h"
#include "boss.h"

// 暂停一下
void pause();

int main() {

	// 实例化管理者对象
	workerManager wm;

	// 定义变量保存用户输入的数字
	int choice = 0;
	while (true) {
		// 调用展示菜单的成员函数	
		wm.show_Menu();
		std::cout << "请输入您的选择：";
		std::cin >> choice;			// 接收用户的选择'

		switch (choice) {
		case 0:		// 退出系统
			wm.ExitSystem();
			break;
		case 1:		// 增加职工
			wm.ADD_Emp();
			pause();
			break;
		case 2:		// 显示职工
			wm.show_Emp();
			pause();
			break;
		case 3:		// 删除职工
			wm.Del_Emp();
			pause();
			break;
		case 4:		// 修改职工
			wm.Mod_Emp();
			pause();
			break;
		case 5:		// 查找职工
			wm.Find_Emp();
			pause();
			break;
		case 6:		// 排序职工
			wm.Sort_emp();
			pause();
			break;
		case 7:		// 清空文档
			wm.Clean_File();
			pause();
			break;
		default:
			system("clear");
			std::cout << "输入有误，请重新输入" << std::endl;
			break;
		}
	}
	


	return 0;
}

// 暂停一下
void pause(){
	std::cout << "按任意键继续";
	std::cin.ignore();
	std::cin.get();		// 通过一个接收字符的动作，实现暂停片刻
}
