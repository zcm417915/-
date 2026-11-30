#ifndef SHAPE_H
 #define SHAPE_H
 #include <iostream>
 #include <vector>
 #include <string>
 #include <fstream>
 using namespace std;
 // ==================== 实验三/四：抽象基类（纯虚函数 + 虚析构）====================
 class Shape
 {
 public:
     virtual double getArea() = 0;               // 纯虚函数：求面积
     virtual double getPerimeter() = 0;          // 纯虚函数：求周长
     virtual string getType() = 0;               // 纯虚函数：返回图形名称
     virtual string getQuestionText() = 0;       // 纯虚函数：返回题目文字
     virtual void showQuestion() = 0;            // 纯虚函数：显示题目
     virtual Shape* clone() = 0;                 // 纯虚函数：深拷贝
     virtual void saveData(ofstream& out) = 0;   // 实验六：把"类型+尺寸"写进文件
     virtual ~Shape() {}                         // 虚析构：基类指针 delete 派生类对象
 };
 // 实验六：从文件读出一个图形对象，返回基类指针
 Shape* loadShape(ifstream& in);
 // ==================== 实验一：三角形题目类（合法性验证）====================
 class Triangle : public Shape
 {
 private:
     double a, b, c;                             // 三条边长
     bool isValid(double x, double y, double z);
 public:
     Triangle();
     Triangle(double a1, double b1, double c1);
     double getA();
     double getB();
     double getC();
     bool setA(double x);
     bool setB(double x);
     bool setC(double x);
     string getTriangleType();
     double getArea();
     double getPerimeter();
     string getType();
     string getQuestionText();
     void showQuestion();
     Shape* clone();
     void saveData(ofstream& out);
 };
 // ==================== 长方形 ====================
 class Rectangle : public Shape
 {
 private:
     double w, h;
 public:
     Rectangle(double w1 = 1, double h1 = 1);
     double getArea();
     double getPerimeter();
     string getType();
     string getQuestionText();
     void showQuestion();
     Shape* clone();
     void saveData(ofstream& out);
 };
 // ==================== 正方形 ====================
 class Square : public Shape
 {
 private:
     double len;
 public:
     Square(double l1 = 1);
     double getArea();
     double getPerimeter();
     string getType();
     string getQuestionText();
     void showQuestion();
     Shape* clone();
     void saveData(ofstream& out);
 };
 // ==================== 圆形 ====================
 class Circle : public Shape
 {
 private:
     double r;
 public:
     Circle(double r1 = 1);
     double getArea();
     double getPerimeter();
     string getType();
     string getQuestionText();
     void showQuestion();
     Shape* clone();
     void saveData(ofstream& out);
 };
 // ==================== 梯形 ====================
 class Trapezoid : public Shape
 {
 private:
     double up, down, h, left, right;
 public:
     Trapezoid(double u = 1, double d = 2, double hh = 1, double l = 1.5, double ri = 1.5);
     double getArea();
     double getPerimeter();
     string getType();
     string getQuestionText();
     void showQuestion();
     Shape* clone();
     void saveData(ofstream& out);
 };
 // ==================== 椭圆（指导书要求的第六种图形）====================
 class Ellipse : public Shape
 {
 private:
     double a, b;
 public:
     Ellipse(double a1 = 3, double b1 = 2);
     double getArea();
     double getPerimeter();
     string getType();
     string getQuestionText();
     void showQuestion();
     Shape* clone();
     void saveData(ofstream& out);
 };
 // ==================== 答题记录类（组合一个图形对象 + 用时）====================
 class Record
 {
 private:
     int id;                                     // 题目编号
     Shape* pShape;                              // 组合：一条记录包含一个图形对象
     double stdArea, stdPeri;                    // 正确答案
     double userArea, userPeri;                  // 用户答案
     bool areaOk, periOk;                        // 面积、周长各自的判题结果
     double timeUsed;                            // 本题用时（秒），扩展需求 4
     string questionText;                        // 题目文字（读回时重新生成）
 public:
     Record(Shape* p = 0, double ua = 0, double up = 0,
            bool aOk = false, bool pOk = false, double t = 0);
     Record(const Record& other);                // 拷贝构造：深拷贝
     Record& operator=(const Record& other);     // 赋值运算符重载：深拷贝
     ~Record();
     void setId(int i);
     int getId();
     Shape* getShape();
     string getQuestionText();
     bool getAreaOk();
     bool getPeriOk();
     bool isCorrect();
     double getTimeUsed();                       // 本题用时
     void setTimeUsed(double t);
     void setUserAnswer(double ua, double up, bool aOk, bool pOk);
     void showRecord();
     bool saveToFile(ofstream& fs);              // 写：类型+尺寸+6个数+用时
     bool loadFromFile(ifstream& fs);            // 读：还原图形与用时
 };
 // ==================== 实验二/三/四/五：题库类（组合多个题目、多条记录）====================
 class QuizBank
 {
 private:
     string bankName;
     vector<Record> recordList;
     vector<Shape*> manualList;
 public:
     QuizBank(string n = "小学生几何题库");
     ~QuizBank();
     string getName();
     int getCount();
     Record& getRecord(int idx);
     const vector<Record>& getList();
     void addRecord(const Record& r);
     void showAll();
     void showWrong();
     bool removeAt(int idx);
     bool removeRecord(int idx);
     void clearAll();
     int getRightCount();
     int getWrongCount();
     double getAverage();
     double getTotalTime();                      // 全部记录累计用时（秒）
     void calcAnswer(Shape* p, double& area, double& peri);
     int addQuestion(Shape* p);
     bool findById(int id);
     bool findByType(const string& type);
     bool judgeArea(Shape* p, double ans);       // 依赖关系：参数是另一类的对象指针
     bool judgePeri(Shape* p, double ans);
     int addManualQuestion(Shape* p);
     bool removeManualQuestion(int idx);
     bool findManualQuestion(int idx);
     void showManualAll();
     int getManualCount();
     void saveManualToFile(const string& fileName);
     void loadManualFromFile(const string& fileName);
 };
 // ==================== 扩展需求 1：用户类（账号 + 累计统计）====================
 class User
 {
 private:
     string name;                                // 用户名（不含空格）
     string password;                            // 密码（课程演示，明文保存）
     int totalQuestions;                         // 累计做题数
     int totalCorrect;                           // 累计答对数
     double totalTime;                           // 累计答题用时（秒）
 public:
     User(string n = "", string p = "", int q = 0, int c = 0, double t = 0);
     string getName();
     string getPassword();
     int getTotalQuestions();
     int getTotalCorrect();
     double getTotalTime();
     double getAccuracy();                       // 正确率（0~100）
     double getAvgTime();                        // 平均每题用时
     void addPractice(int n, int right, double seconds);   // 累加一次练习成绩
 };
 // ==================== 扩展需求 1/3/4：用户管理类（注册 登录 注销 排行榜）====================
 class UserManager
 {
 private:
     vector<User> userList;                      // 全部用户（vector 容器）
     string fileName;                            // 用户数据文件
     int findIndex(const string& name);          // 按名字找下标，找不到返回 -1
 public:
     UserManager(string file = "users.txt");
     bool loadFromFile();                        // 启动时读入用户与统计
     bool saveToFile();                          // 注册、答题、退出时写回
     int getCount();
     User& getUser(int idx);
     bool exists(const string& name);
     int registerUser(const string& name, const string& password);  // 成功返回下标
     int loginUser(const string& name, const string& password);     // 成功返回下标
     bool addPractice(const string& name, int n, int right, double seconds);
     void showAccuracyRank();                    // 排行榜一：按正确率排序
     void showTimeRank();                        // 排行榜二：按平均用时排序
     void showMyRank(const string& name);        // 查看自己的两个名次
 };
 #endif
