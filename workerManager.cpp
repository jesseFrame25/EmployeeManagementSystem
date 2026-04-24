#include "workerManager.h"

workerManager::workerManager() {
	// 情况一：若文件不存在
	std::ifstream ifs;
	ifs.open(FILENAME, std::ios::in);		// 读文件

	if (!ifs.is_open())
	{
		std::cout << "文件不存在" << std::endl;
		// 初始化属性
		// 初始化记录人数
		this->m_EmpNum = 0;
		// 初始化数组指针
		this->m_EmpArray = NULL;
		// 初始化文件是否为空
		this->m_FileIsempty = true;

		ifs.close();

		return;
	}
	
	// 情况二：若文件存在但内容为空
	char ch;
	ifs >> ch;
	if(ifs.eof()){
		// 文件为空
		std::cout << "文件为空！" << std::endl;
		// 初始化记录人数
		this->m_EmpNum = 0;
		// 初始化数组指针
		this->m_EmpArray = NULL;
		// 初始化文件是否为空
		this->m_FileIsempty = true;

		ifs.close();

		return;
	}

	// 情况三：文件存在且文件中有数据
	int num = this->get_EmpNum();
	std::cout << "职工的人数为：" << num << std::endl;
	this->m_EmpNum = num;

	// 开辟空间
	this->m_EmpArray = new Worker*[this->m_EmpNum];
	// 将文件中的数据存到数组中
	this->init_Emp();
	// 初始化文件不为空
	this->m_FileIsempty = false;

}

// 展示菜单
void workerManager::show_Menu() {
	std::cout << "******************************************" << std::endl;
	std::cout << "*********  欢迎使用职工管理系统  *********" << std::endl;
	std::cout << "************  0.退出管理程序  ************" << std::endl;
	std::cout << "************  1.增加职工信息  ************" << std::endl;
	std::cout << "************  2.显示职工信息  ************" << std::endl;
	std::cout << "************  3.删除职工信息  ************" << std::endl;
	std::cout << "************  4.修改职工信息  ************" << std::endl;
	std::cout << "************  5.查找职工信息  ************" << std::endl;
	std::cout << "************  6.按照编号排序  ************" << std::endl;
	std::cout << "************  7.清空所有文档  ************" << std::endl;
	std::cout << std::endl;
}

// 退出系统
void workerManager::ExitSystem() {
	std::cout << "欢迎下次使用" << std::endl;
	system("clear");
	exit(0);
}

// 实现添加员工函数
void workerManager::ADD_Emp() {
	std::cout << "请输入添加职工数量：" << std::endl;
	int addNum = 0;		// 保存用户输入员工的数量	
	std::cin >> addNum;

	if (addNum > 0) {
		// 添加
		// 计算新添加的空间大小
		int newSize = this->m_EmpNum + addNum;		// 新空间人数 = 原来记录人数 + 新增人数

		// 开辟新空间
		Worker** newSpace = new Worker * [newSize];

		// 判断原空间不为空的话，将原空间的内容放在新空间下
		if (this->m_EmpArray != NULL) {
			for (int i = 0; i < this->m_EmpNum; i++){
				newSpace[i] = this->m_EmpArray[i];
				}
			}

		// 建立临时worker变量，处理每一次循环要输入的那个员工的信息，循环来自用户当前次输入的新增员工人数
		for (int i = 0; i < addNum; i++ ){	
				Worker* worker = NULL;
				int id;						// 临时记录员工编号
				std::string name;			// 临时记录员工姓名
				int dSelect;				// 临时记录员工职位

				do{
					std::cout << "请输入第" << i + 1  << "个新员工的员工编号：";
					std::cin >> id;
				}while(this->IdIsSame(id));
				
				std::cout << "请输入第" << i + 1 << "个新员工的员工姓名：";
				std::cin >> name;

				std::cout << "请输入第" << i + 1 << "个新员工的员工部门编号：" << std::endl;
				std::cout << "1.普通员工" << std::endl;
				std::cout << "2.经理" << std::endl;
				std::cout << "3.老板" << std::endl;

				// 通过选择判断此次添加的员工是什么职位
				std::cin >> dSelect;
				switch(dSelect) {
					case 1:
						worker = new Employee(id, name, 1);
						break;
					case 2:
						worker = new Manager(id, name, 2);
						break;
					case 3:
						worker = new Boss(id, name, 3);
						break;
					default:
					std::cout << "您的输入有误！" << std::endl;
				}			
				
				newSpace[this->m_EmpNum + i] = worker;
			}

			// 将数组最大值更新
			this->m_EmpNum = newSize;

			// 释放原有空间
			delete[] this->m_EmpArray;

			// 更新新空间的指向
			this->m_EmpArray = newSpace;
			
			// 更新职工不为空标志
			this->m_FileIsempty = false;

			std::cout << "成功添加" << addNum << "名新员工的信息" << std::endl;
			

			// 调用保存函数
			this->save();
	}
	else {
		std::cout << "输入数据有误" << std::endl;
	}
}

// 保存文件
void workerManager::save() {
	std::ofstream ofs;
	ofs.open(FILENAME, std::ios::out); //用输出的方式打开文件	-- 写文件

	// 将每个人的数据写到文件中
	for (int i = 0; i < this->m_EmpNum; i++) {
		ofs << this->m_EmpArray[i]->m_Id << " "
			<< this->m_EmpArray[i]->m_Name << " "
			<< this->m_EmpArray[i]->m_Deptid << std::endl;
	}
	
	ofs.close();

}

// 统计文件中的人数
	int workerManager::get_EmpNum(){
		std::ifstream ifs;
		ifs.open(FILENAME, std::ios::in);		// 打开文件

		int id;
		std::string name;
		int dId;

		int num = 0;
		while (ifs >> id && ifs >> name && ifs >> dId)
		{
			// 统计人数变量
			num++;
		}
		return num;
	}

	// 初始化员工
	void workerManager::init_Emp(){
		std::ifstream ifs;
		ifs.open(FILENAME, std::ios::in);
		
		int id;
		std::string name;
		int dId;

		int index = 0;
		while (ifs >> id && ifs >> name && ifs >> dId){
				Worker* worker = NULL;

				if (dId == 1) {			// 普通职工
					worker = new Employee(id, name, dId);
				}else if (dId == 2) {	// 经理
					worker = new Manager(id, name, dId);
				}else if (dId == 3) {	// 老板
					worker = new Boss(id, name, dId);
				}
				this->m_EmpArray[index] = worker;
				index++;
		}
		// 关闭文件
			ifs.close();
	}

	// 展示所有员工
	void workerManager::show_Emp(){
		if (this->m_FileIsempty) {
			std::cout << "文件不存在或记录为空" << std::endl;
		} else{
			for (int i = 0; i < this->m_EmpNum; i++) {
				// 利用多态调用窗口
				this->m_EmpArray[i]->showInfo();
			}
		}
	}

	// 删除员工
	void workerManager::Del_Emp(){
		if (m_FileIsempty){
			std::cout << "文件不存在或记录为空！" << std::endl;
		}else{
			// 按照员工编号进行删除
			std::cout << "请输入您想删除员工的员工编号：";
			int id = 0;
			std::cin >> id;

			int index = IsExist(id);
			if (index != -1) {			// 说明员工存在
				for (int i = index; i < this->m_EmpNum - 1; i++){
					// 数据前移
					this->m_EmpArray[i] = this->m_EmpArray[i + 1];
				}
				this->m_EmpNum--;		// 更新数组中记录的人员个数
				// 数据同步更新到文件中
				this->save();
				std::cout << "删除成功！" << std::endl;
			}else{
					std::cout << "删除失败，未找到该职工" << std::endl;
			}
		}
		if (m_EmpNum == 0) {
			this->m_FileIsempty = true;
		}
		
	}

	// 判断员工是否存在，若存在返回员工在数组中的所在位置，若不存在返回-1
	int workerManager::IsExist(int id){
		int index = -1;		// 保存员工是否存在的标志，若存在则储存下标，若不存在则储存-1

		for (int i = 0; i < this->m_EmpNum; i++) {
			if (this->m_EmpArray[i]->m_Id == id){
				index = i;
				break;
			}
		}
		return index;
	}

	// 修改职工
	void workerManager::Mod_Emp(){
		if (this->m_FileIsempty){
			std::cout << "文件不存在或记录为空！" << std::endl;
		}else{
			std::cout << "请输入要修改的职工的员工编号" << std::endl;
			int id;
			std::cin >> id;

			int ret = this->IsExist(id);		// 判断员工是否存在，不存在返回-1，存在返回下标
			if (ret != -1) {					
				// 找到查找到此编号的员工
				delete this->m_EmpArray[ret];
				
				// 录入新的信息
				int newId = 0;
				std::string name = "";
				int dSelect = 0;

			again:
				std::cout << "查找到员工编号为" << id << "的员工，请输入新的员工编号：";
				std::cin >> newId;
				if (this->IdIsSame(newId)){
					goto again;
				}
				std::cout << "请输入新的姓名：";
				std::cin >> name;
				std::cout << "请输入新的岗位：" << std::endl;
				std::cout << "1.普通员工" << std::endl;
				std::cout << "2.经理" << std::endl;
				std::cout << "3.老板" << std::endl;

				std::cin >> dSelect;

				Worker* worker = NULL;
				switch(dSelect) {
					case 1:
						worker = new Employee(newId, name, 1);
						break;
					case 2:
						worker = new Manager(newId, name, 2);
						break;
					case 3:
						worker = new Boss(newId, name, 3);
						break;
					default:
					std::cout << "您的输入有误！" << std::endl;
				}	
				// 更新数据到数组中
				this->m_EmpArray[ret] = worker;
				std::cout << "修改成功"	<< std::endl;

				// 保存文件
				this->save();
			}else{
				std::cout << "修改失败，未找到该员工" << std::endl;
			}
		}
	}

	// 判断新添加的员工编号是否重复，重复返回1，不重复返回零
	int workerManager::IdIsSame(int id){
		for (int i = 0; i < this->m_EmpNum; i++){
			if (this->m_EmpArray[i]->m_Id == id){
				std::cout << "您输入的员工编号重复，请核对后重新输入！" << std::endl;
				return 1;
			}
		}
		return 0;
	}

	// 查找职工
	void workerManager::Find_Emp(){
		if (this->m_FileIsempty){
			std::cout << "文件不存在或内容为空！" << std::endl;
		}else {
			// 可以通过“按照员工编号”或“按照员工姓名”两种方式查找
			std::cout << "请输入查找方式：" << std::endl;
			std::cout << "1、按照员工编号查找" << std::endl;
			std::cout << "2、按照员工姓名查找" << std::endl;
			int select = 0;
		again:
			std::cin >> select;

			if (select == 1){			// 按照编号查
				int id;
				std::cout << "请输入您想查找的员工编号：";
				std::cin >> id;
				for (int i = 0; i < this->m_EmpNum; i++){
					if (this->m_EmpArray[i]->m_Id == id) {
						std::cout << "成功找到编号为" << id << "的员工！！！" << std::endl;
						this->m_EmpArray[i]->showInfo();
						break;		// 编号不允许重复，所以找到唯一后可以break退出循环
					}else{
						std::cout << "没有找到该员工" << std::endl;
					}
				}

			}else if(select == 2) {		// 按照姓名查
				std::string name;
				std::cout << "请输入您想查找的员工姓名" << std::endl;
				std::cin >> name;
				for (int i = 0; i < this->m_EmpNum; i++) {
					if (this->m_EmpArray[i]->m_Name == name) {
						std::cout << "成功找到姓名为" << name << "的员工！！！" << std::endl;
						this->m_EmpArray[i]->showInfo();
					}else{
						std::cout << "没有找到该员工" << std::endl;
					}
				}
			}else {
				std::cout << "您的输入有误，请重新尝试：";
				goto again;
			}
		}
	}

	// 排序职工
	void workerManager::Sort_emp(){
		if(this->m_FileIsempty){
			std::cout << "文件不存在或记录为空！" << std::endl;
		}else {
			std::cout << "请选择排序方式：" << std::endl;
			std::cout << "1、按职工号进行升序" << std::endl;
			std::cout << "2、按职工号进行降序" << std::endl;

			int select = 0;
			std::cin >> select;

			for (int i = 0; i < this->m_EmpNum; i++) {
				int minOrMax = i;
				for (int j = i + 1; j < m_EmpNum; j++) {
					if (select == 1){			// 升序
						if (m_EmpArray[minOrMax]->m_Id > m_EmpArray[j]->m_Id) {
							minOrMax = j;
						}
					}else {						// 降序
						if (m_EmpArray[minOrMax]->m_Id < m_EmpArray[j]->m_Id) {
							minOrMax = j;
						}
					}
				}
				if (i != minOrMax) {
					Worker* temp = m_EmpArray[i];
					m_EmpArray[i] = m_EmpArray[minOrMax];
					m_EmpArray[minOrMax] = temp;
				}
			}
			std::cout << "排序成功" << std::endl;
			this->save();
		}
	}

	// 清空文件
	void workerManager::Clean_File(){
		std::cout << "确认清空数据吗？" << std::endl;
		std::cout << "1、确认清空" << std::endl;
		std::cout << "2、我再想想" << std::endl;
		int select = 0;
		std::cin >> select;

		if (select == 1) {		// 清空
			std::ofstream ofs(FILENAME, std::ios::trunc);		// 删除文件后重新创建
			ofs.close();

			if (this->m_EmpArray != NULL) {
				// 删除堆区的每个职工对象
				for (int i = 0; i < this->m_EmpNum; i++) {
					delete this->m_EmpArray[i];
				}
				// 删除堆区数组指针
				delete[] this->m_EmpArray;
				this->m_EmpArray = NULL;
				this->m_EmpNum = 0;
				this->m_FileIsempty = true;
			}
			std::cout << "清空成功" << std::endl;
		}
	}

workerManager::~workerManager() {
	if (this->m_EmpArray != NULL) {
		for (int i = 0; i < this->m_EmpNum; i++) {
			delete this->m_EmpArray[i];
		}
		delete[] this->m_EmpArray;
		this->m_EmpArray = NULL;
		this->m_EmpNum = 0;
	}
}
