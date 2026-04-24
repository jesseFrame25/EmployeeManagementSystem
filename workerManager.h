#pragma once		// 防止头文件重复包含
#include <iostream>
#include <fstream>
#define FILENAME "empFile.txt"

#include "worker.h"
#include "employee.h"
#include "manager.h"
#include "boss.h"

class workerManager {
public:
	workerManager();

	// 展示菜单
	void show_Menu();

	// 退出系统
	void ExitSystem();

	// 记录职工人数
	int m_EmpNum;

	// 保存文件
	void save();

	// 职工数组指针
	Worker** m_EmpArray;

	// 添加职工函数
	void ADD_Emp();

	// 判断文件是否为空 标志
	bool m_FileIsempty;

	// 统计文件中的人数
	int get_EmpNum();

	// 初始化员工
	void init_Emp();

	// 展示所有员工
	void show_Emp();

	// 删除员工
	void Del_Emp();

	// 判断员工是否存在，若存在返回员工在数组中的所在位置，若不存在返回-1
	int IsExist(int id);

	// 修改职工
	void Mod_Emp();

	// 判断新添加的员工编号是否重复，重复返回1，不重复返回零
	int IdIsSame(int id);

	// 查找职工
	void Find_Emp();

	// 排序职工
	void Sort_emp();

	// 清空文件
	void Clean_File();

    ~workerManager();

};
