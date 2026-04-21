// 普通员工文件
#pragma once
#include <iostream>

#include "worker.h"


class Employee :public Worker {

public:

	// 构造函数
	Employee(int id, std::string name, int dId);

	// 显示个人信息
	virtual void showInfo() override;

	// 获取岗位名称
	virtual std::string getDeptName() override;

};