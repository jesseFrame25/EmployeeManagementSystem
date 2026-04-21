#pragma once
#include <iostream>

#include "worker.h"

// 经理类
class Manager : public Worker {
public:
	Manager(int id, std::string name, int dId);

	// 显示个人信息
	virtual void showInfo() override;

	// 获取岗位名称
	virtual std::string getDeptName() override;
	
};