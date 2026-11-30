#include "shape.h"
 #include <cmath>
 #include <sstream>
 #define PI 3.1415926
 // 小工具：把 double 转成文字，去掉多余的小数位
 static string numStr(double v)
 {
     ostringstream oss;
     oss << v;
     return oss.str();
 }
 // ==================== Triangle（实验一） ====================
 bool Triangle::isValid(double x, double y, double z)
 {
     return (x > 0 && y > 0 && z > 0 && (x + y > z) && (x + z > y) && (y + z > x));
 }
 Triangle::Triangle()                                 // 默认构造函数
 {
     a = 3; b = 4; c = 5;
 }
 Triangle::Triangle(double a1, double b1, double c1)
 {
     if (isValid(a1, b1, c1)) { a = a1; b = b1; c = c1; }
     else { a = 3; b = 4; c = 5; }                    // 非法输入时退回默认三角形
 }
 double Triangle::getA() { return a; }
 double Triangle::getB() { return b; }
 double Triangle::getC() { return c; }
 bool Triangle::setA(double x)
 {
     if (!isValid(x, b, c)) return false;             // 修改前先验证合法性
     a = x; return true;
 }
 bool Triangle::setB(double x)
 {
     if (!isValid(a, x, c)) return false;
     b = x; return true;
 }
 bool Triangle::setC(double x)
 {
     if (!isValid(a, b, x)) return false;
     c = x; return true;
 }
 string Triangle::getTriangleType()
 {
     if (a == b && b == c) return "等边三角形";
     if (a == b || a == c || b == c) return "等腰三角形";
     double x = a, y = b, z = c;
     if (x < y) { double t = x; x = y; y = t; }
     if (x < z) { double t = x; x = z; z = t; }
     if (fabs(x * x - (y * y + z * z)) < 0.001) return "直角三角形";
     return "一般三角形";
 }
 double Triangle::getArea()
 {
     double p = (a + b + c) / 2;
     return sqrt(p * (p - a) * (p - b) * (p - c));    // 海伦公式
 }
 double Triangle::getPerimeter() { return a + b + c; }
 string Triangle::getType() { return "三角形"; }
 string Triangle::getQuestionText()
 {
     return "三角形，三边：" + numStr(a) + " " + numStr(b) + " " + numStr(c);
 }
 void Triangle::showQuestion()
 {
     cout << getQuestionText() << endl;
 }
 Shape* Triangle::clone() { return new Triangle(a, b, c); }
 void Triangle::saveData(ofstream& out)
 {
     out << "T " << a << " " << b << " " << c << " ";
 }
 // ==================== Rectangle ====================
 Rectangle::Rectangle(double w1, double h1) : w(w1), h(h1) {}
 double Rectangle::getArea() { return w * h; }
 double Rectangle::getPerimeter() { return 2 * (w + h); }
 string Rectangle::getType() { return "长方形"; }
 string Rectangle::getQuestionText()
 {
     return "长方形，宽=" + numStr(w) + " 高=" + numStr(h);
 }
 void Rectangle::showQuestion() { cout << getQuestionText() << endl; }
 Shape* Rectangle::clone() { return new Rectangle(w, h); }
 void Rectangle::saveData(ofstream& out)
 {
     out << "R " << w << " " << h << " ";
 }
 // ==================== Square ====================
 Square::Square(double l1) : len(l1) {}
 double Square::getArea() { return len * len; }
 double Square::getPerimeter() { return 4 * len; }
 string Square::getType() { return "正方形"; }
 string Square::getQuestionText()
 {
     return "正方形，边长=" + numStr(len);
 }
 void Square::showQuestion() { cout << getQuestionText() << endl; }
 Shape* Square::clone() { return new Square(len); }
 void Square::saveData(ofstream& out)
 {
     out << "S " << len << " ";
 }
 // ==================== Circle ====================
 Circle::Circle(double r1) : r(r1) {}
 double Circle::getArea() { return PI * r * r; }
 double Circle::getPerimeter() { return 2 * PI * r; }
 string Circle::getType() { return "圆形"; }
 string Circle::getQuestionText()
 {
     return "圆形，半径=" + numStr(r);
 }
 void Circle::showQuestion() { cout << getQuestionText() << endl; }
 Shape* Circle::clone() { return new Circle(r); }
 void Circle::saveData(ofstream& out)
 {
     out << "C " << r << " ";
 }
 // ==================== Trapezoid ====================
 Trapezoid::Trapezoid(double u, double d, double hh, double l, double ri)
     : up(u), down(d), h(hh), left(l), right(ri) {}
 double Trapezoid::getArea() { return (up + down) * h / 2.0; }
 double Trapezoid::getPerimeter() { return up + down + left + right; }
 string Trapezoid::getType() { return "梯形"; }
 string Trapezoid::getQuestionText()
 {
     return "梯形，上底=" + numStr(up) + " 下底=" + numStr(down) + " 高=" + numStr(h)
          + " 左腰=" + numStr(left) + " 右腰=" + numStr(right);
 }
 void Trapezoid::showQuestion() { cout << getQuestionText() << endl; }
 Shape* Trapezoid::clone() { return new Trapezoid(up, down, h, left, right); }
 void Trapezoid::saveData(ofstream& out)
 {
     out << "Z " << up << " " << down << " " << h << " " << left << " " << right << " ";
 }
 // ==================== Ellipse 椭圆 ====================
 Ellipse::Ellipse(double a1, double b1) : a(a1), b(b1) {}
 double Ellipse::getArea() { return PI * a * b; }
 double Ellipse::getPerimeter()
 {
     // 拉马努金近似公式：C ≈ π(a+b)[1 + 3h/(10+√(4-3h)]，h = (a-b)^2/(a+b)^2
     double hh = ((a - b) * (a - b)) / ((a + b) * (a + b));
     return PI * (a + b) * (1 + 3 * hh / (10 + sqrt(4 - 3 * hh)));
 }
 string Ellipse::getType() { return "椭圆"; }
 string Ellipse::getQuestionText()
 {
     return "椭圆，长半轴=" + numStr(a) + " 短半轴=" + numStr(b);
 }
 void Ellipse::showQuestion() { cout << getQuestionText() << endl; }
 Shape* Ellipse::clone() { return new Ellipse(a, b); }
 void Ellipse::saveData(ofstream& out)
 {
     out << "E " << a << " " << b << " ";
 }
 // ==================== 实验六：从文件读出一个图形对象 ====================
 Shape* loadShape(ifstream& in)
 {
     string code;
     if (!(in >> code)) return 0;                 // 文件读完，返回空指针
     double x, y, z, u, v;
     if (code == "T")
     {
         if (!(in >> x >> y >> z)) return 0;
         return new Triangle(x, y, z);
     }
     if (code == "R")
     {
         if (!(in >> x >> y)) return 0;
         return new Rectangle(x, y);
     }
     if (code == "S")
     {
         if (!(in >> x)) return 0;
         return new Square(x);
     }
     if (code == "C")
     {
         if (!(in >> x)) return 0;
         return new Circle(x);
     }
     if (code == "Z")
     {
         if (!(in >> x >> y >> z >> u >> v)) return 0;
         return new Trapezoid(x, y, z, u, v);
     }
     if (code == "E")
     {
         if (!(in >> x >> y)) return 0;
         return new Ellipse(x, y);
     }
     return 0;
 }
 // ==================== Record（组合 + 三法则 + 文件读写） ====================
 Record::Record(Shape* p, double ua, double up, bool aOk, bool pOk, double t)
 {
     id = 0;
     if (p != 0)
     {
         pShape = p->clone();
         pShape = p->clone();
         stdArea = p->getArea();
         stdPeri = p->getPerimeter();
         questionText = p->getQuestionText();
     }
     else
     {
         pShape = 0; stdArea = 0; stdPeri = 0; questionText = "";
     }
     userArea = ua; userPeri = up; areaOk = aOk; periOk = pOk;
     timeUsed = t;                                 // 本题用时（秒）
 }
 Record::Record(const Record& other)              // 拷贝构造：深拷贝
 {
     id = other.id;
     pShape = (other.pShape != 0) ? other.pShape->clone() : 0;
     stdArea = other.stdArea; stdPeri = other.stdPeri;
     userArea = other.userArea; userPeri = other.userPeri;
     areaOk = other.areaOk; periOk = other.periOk;
     timeUsed = other.timeUsed;                    // 用时也要跟着深拷贝
     questionText = other.questionText;
 }
 Record& Record::operator=(const Record& other)   // 赋值运算符重载：先释放自己再深拷贝
 {
     if (this == &other) return *this;
     if (pShape != 0) { delete pShape; pShape = 0; }
     id = other.id;
     pShape = (other.pShape != 0) ? other.pShape->clone() : 0;
     stdArea = other.stdArea; stdPeri = other.stdPeri;
     userArea = other.userArea; userPeri = other.userPeri;
     areaOk = other.areaOk; periOk = other.periOk;
     timeUsed = other.timeUsed;
     questionText = other.questionText;
     return *this;
 }
 Record::~Record()
 {
     if (pShape != 0) { delete pShape; pShape = 0; }
 }
 void Record::setId(int i) { id = i; }
 int Record::getId() { return id; }
 Shape* Record::getShape() { return pShape; }
 string Record::getQuestionText() { return questionText; }
 bool Record::getAreaOk() { return areaOk; }
 bool Record::getPeriOk() { return periOk; }
 bool Record::isCorrect() { return areaOk && periOk; }
 double Record::getTimeUsed() { return timeUsed; }
 void Record::setTimeUsed(double t) { timeUsed = t; }
 void Record::setUserAnswer(double ua, double up, bool aOk, bool pOk)
 {
     userArea = ua; userPeri = up; areaOk = aOk; periOk = pOk;
 }
 void Record::showRecord()
 {
     cout << "【" << questionText << "】"
          << " 你的答案：面积" << userArea << " 周长" << userPeri
          << " 正确面积：" << stdArea
          << " 正确周长：" << stdPeri
          << " 答题结果：" << (isCorrect() ? "正确" : "错误")
          << " 用时：" << timeUsed << " 秒" << endl;
 }
 bool Record::saveToFile(ofstream& fs)
 {
     if (pShape == 0) return false;
     pShape->saveData(fs);                        // 先写图形类型和尺寸
     fs << stdArea << " " << stdPeri << " "
        << userArea << " " << userPeri << " "
        << (areaOk ? 1 : 0) << " " << (periOk ? 1 : 0) << " "
        << timeUsed << endl;                      // 最后多写一个"用时"
     return true;
 }
 bool Record::loadFromFile(ifstream& fs)
 {
     Shape* p = loadShape(fs);                    // 按文件里的类型和尺寸重建图形
     if (p == 0) return false;                    // 读到文件末尾就结束
     double sArea, sPeri, aArea, aPeri;
     int aOk, pOk;
     if (!(fs >> sArea >> sPeri >> aArea >> aPeri >> aOk >> pOk))
     {
         delete p;
         return false;
     }
     if (pShape != 0) { delete pShape; pShape = 0; }
     pShape = p;
     stdArea = sArea; stdPeri = sPeri;
     userArea = aArea; userPeri = aPeri;
     areaOk = (aOk == 1);
     periOk = (pOk == 1);
     timeUsed = 0;
     fs >> timeUsed;                              // 没有用时字段（旧文件）就按 0 处理
     if (!fs) { fs.clear(); }
     questionText = p->getQuestionText();         // 题目文字重新生成
     return true;
 }
 // ==================== QuizBank（题库类） ====================
 QuizBank::QuizBank(string n)
 {
     bankName = n;
 }
 QuizBank::~QuizBank()
 {
     for (int i = 0; i < (int)manualList.size(); i++)
         if (manualList[i] != 0) { delete manualList[i]; manualList[i] = 0; }
     manualList.clear();
 }
 string QuizBank::getName() { return bankName; }
 int QuizBank::getCount() { return (int)recordList.size(); }
 Record& QuizBank::getRecord(int idx) { return recordList[idx]; }
 const vector<Record>& QuizBank::getList() { return recordList; }
 void QuizBank::addRecord(const Record& r)        // 增加一条记录
 {
     recordList.push_back(r);                     // vector 尾部追加，自动调用深拷贝
     recordList[recordList.size() - 1].setId((int)recordList.size());
 }
 void QuizBank::showAll()                         // 查询/回看
 {
     if (recordList.size() == 0) { cout << "暂无做过的题目记录。" << endl; return; }
     cout << "题库【" << bankName << "】共 " << recordList.size() << " 条记录：" << endl;
     for (int i = 0; i < (int)recordList.size(); i++)
     {
         cout << "[" << i << "] ";
         recordList[i].showRecord();
     }
 }
 void QuizBank::showWrong()                        // 只看错题
 {
     int cnt = 0;
     if (recordList.size() == 0) { cout << "暂无做过的题目记录。" << endl; return; }
     for (int i = 0; i < (int)recordList.size(); i++)
     {
         if (!recordList[i].isCorrect())
         {
             cout << "[" << i << "] ";
             recordList[i].showRecord();
             cnt++;
         }
     }
     if (cnt == 0) cout << "太厉害啦！目前没有错题。" << endl;
     else cout << "一共有 " << cnt << " 道错题。" << endl;
 }
 bool QuizBank::removeAt(int idx)                  // 删除题目
 {
     if (idx < 0 || idx >= (int)recordList.size()) return false;
     recordList.erase(recordList.begin() + idx);   // 迭代器删除
     return true;
 }
 bool QuizBank::removeRecord(int idx)              // 按编号删除一条作答记录
 {
     if (idx < 0 || idx >= (int)recordList.size()) return false;
     recordList.erase(recordList.begin() + idx);   // 删除后自动析构，图形对象一起释放
     for (int i = 0; i < (int)recordList.size(); i++)   // 重新编号
         recordList[i].setId(i + 1);
     return true;
 }
 void QuizBank::clearAll() { recordList.clear(); }
 int QuizBank::getRightCount()
 {
     int cnt = 0;
     for (int i = 0; i < (int)recordList.size(); i++)
         if (recordList[i].isCorrect()) cnt++;
     return cnt;
 }
 int QuizBank::getWrongCount() { return getCount() - getRightCount(); }
 double QuizBank::getTotalTime()                   // 累计用时：扩展需求 4
 {
     double t = 0;
     for (int i = 0; i < (int)recordList.size(); i++)
         t += recordList[i].getTimeUsed();
     return t;
 }
 double QuizBank::getAverage()                     // 平均分：每题 1 分
 {
     if (recordList.size() == 0) return 0;
     return (double)getRightCount() / recordList.size();
 }
 void QuizBank::calcAnswer(Shape* p, double& area, double& peri)
 {
     area = p->getArea();
     peri = p->getPerimeter();
 }
 int QuizBank::addQuestion(Shape* p)               // 向题库内增加题目（没有作答）
 {
     Record r(p, 0, 0, false, false);
     addRecord(r);
     return getCount();
 }
 bool QuizBank::findById(int id)                   // 按编号查询作答记录
 {
     for (int i = 0; i < (int)recordList.size(); i++)
     {
         if (recordList[i].getId() == id)
         {
             cout << "[" << i << "] ";
             recordList[i].showRecord();
             return true;
         }
     }
     cout << "未找到编号为 " << id << " 的记录。" << endl;
     return false;
 }
 bool QuizBank::findByType(const string& type)     // 按图形类型查作答记录
 {
     int cnt = 0;
     for (int i = 0; i < (int)recordList.size(); i++)
     {
         if (recordList[i].getShape()->getType() == type)
         {
             cout << "[" << i << "] ";
             recordList[i].showRecord();
             cnt++;
         }
     }
     if (cnt == 0) { cout << "作答记录中没有 " << type << " 的题目。" << endl; return false; }
     cout << "共找到 " << cnt << " 条 " << type << " 的记录。" << endl;
     return true;
 }
 bool QuizBank::judgeArea(Shape* p, double ans)    // 依赖关系：使用另一个类的对象指针
 {
     double t = p->getArea();
     double tol = 0.01 * fabs(t) + 0.05;            // 1% 相对容差 + 0.05，避免误判
     return fabs(ans - t) <= tol;
 }
 bool QuizBank::judgePeri(Shape* p, double ans)
 {
     double t = p->getPerimeter();
     double tol = 0.01 * fabs(t) + 0.05;
     return fabs(ans - t) <= tol;
 }
 // ==================== 手动题库 ====================
 int QuizBank::addManualQuestion(Shape* p)
 {
     if (p == 0) return 0;
     manualList.push_back(p->clone());
     return (int)manualList.size();
 }
 bool QuizBank::removeManualQuestion(int idx)
 {
     if (idx < 0 || idx >= (int)manualList.size()) return false;
     delete manualList[idx];
     manualList.erase(manualList.begin() + idx);
     return true;
 }
 bool QuizBank::findManualQuestion(int idx)
 {
     if (idx < 0 || idx >= (int)manualList.size()) return false;
     Shape* p = manualList[idx];
     cout << "编号" << idx + 1 << "  ";
     p->showQuestion();
     cout << "        标准答案：面积 " << p->getArea() << "，周长 " << p->getPerimeter() << endl;
     return true;
 }
 void QuizBank::showManualAll()
 {
     if (manualList.size() == 0) { cout << "手动题库为空。" << endl; return; }
     cout << "手动题库共 " << manualList.size() << " 道题目：" << endl;
     for (int i = 0; i < (int)manualList.size(); i++)
         findManualQuestion(i);
 }
 int QuizBank::getManualCount() { return (int)manualList.size(); }
 void QuizBank::saveManualToFile(const string& fileName)   // 手动题库写文件
 {
     ofstream out(fileName.c_str());
     if (!out) return;
     for (int i = 0; i < (int)manualList.size(); i++)
         manualList[i]->saveData(out);
     out.close();
 }
 void QuizBank::loadManualFromFile(const string& fileName) // 手动题库读文件
 {
     ifstream in(fileName.c_str());
     if (!in) return;
     while (1)
     {
         Shape* p = loadShape(in);
         if (p == 0) break;                        // 读到末尾
         manualList.push_back(p);
     }
     in.close();
 }
 // ==================== 扩展需求：User / UserManager 实现 ====================
 User::User(string n, string p, int q, int c, double t)
 {
     name = n; password = p;
     totalQuestions = q; totalCorrect = c; totalTime = t;
 }
 string User::getName() { return name; }
 string User::getPassword() { return password; }
 int User::getTotalQuestions() { return totalQuestions; }
 int User::getTotalCorrect() { return totalCorrect; }
 double User::getTotalTime() { return totalTime; }
 double User::getAccuracy()
 {
     if (totalQuestions <= 0) return 0;
     return 100.0 * totalCorrect / totalQuestions;
 }
 double User::getAvgTime()
 {
     if (totalQuestions <= 0) return 0;
     return totalTime / totalQuestions;
 }
 void User::addPractice(int n, int right, double seconds)   // 一次练习结束后累加
 {
     totalQuestions += n;
     totalCorrect += right;
     totalTime += seconds;
 }
 UserManager::UserManager(string file) { fileName = file; }
 int UserManager::findIndex(const string& name)
 {
     for (int i = 0; i < (int)userList.size(); i++)
         if (userList[i].getName() == name) return i;
     return -1;
 }
 int UserManager::getCount() { return (int)userList.size(); }
 User& UserManager::getUser(int idx) { return userList[idx]; }
 bool UserManager::loadFromFile()                        // 一行：名字 密码 做题数 答对数 总用时
 {
     ifstream in(fileName.c_str());
     if (!in) return false;
     userList.clear();
     string nm, pw;
     int q, c;
     double t;
     while (in >> nm >> pw >> q >> c >> t)
         userList.push_back(User(nm, pw, q, c, t));
     in.close();
     return true;
 }
 bool UserManager::saveToFile()
 {
     ofstream out(fileName.c_str());
     if (!out) return false;
     for (int i = 0; i < (int)userList.size(); i++)
         out << userList[i].getName() << " " << userList[i].getPassword() << " "
             << userList[i].getTotalQuestions() << " " << userList[i].getTotalCorrect() << " "
             << userList[i].getTotalTime() << endl;
     out.close();
     return true;
 }
 bool UserManager::exists(const string& name) { return findIndex(name) >= 0; }
 int UserManager::registerUser(const string& name, const string& password)
 {
     if (name == "" || password == "") return -1;
     if (exists(name)) return -2;                        // 用户名已存在
     userList.push_back(User(name, password, 0, 0, 0));
     saveToFile();
     return (int)userList.size() - 1;
 }
 int UserManager::loginUser(const string& name, const string& password)
 {
     int idx = findIndex(name);
     if (idx < 0) return -1;                             // 用户不存在
     if (userList[idx].getPassword() != password) return -2;  // 密码不对
     return idx;
 }
 bool UserManager::addPractice(const string& name, int n, int right, double seconds)
 {
     int idx = findIndex(name);
     if (idx < 0) return false;
     userList[idx].addPractice(n, right, seconds);
     saveToFile();                                       // 立即落盘，关掉也不丢
     return true;
 }
 // ---- 排行榜一：正确率降序（正确率相同比用时短的靠前）----
 void UserManager::showAccuracyRank()
 {
     if (userList.size() == 0) { cout << "还没有任何用户数据。" << endl; return; }
     vector<User> v = userList;
     for (int i = 0; i < (int)v.size() - 1; i++)         // 冒泡排序（C++98，无 lambda）
         for (int j = 0; j < (int)v.size() - 1 - i; j++)
         {
             bool swapIt = false;
             if (v[j].getAccuracy() < v[j + 1].getAccuracy()) swapIt = true;
             else if (v[j].getAccuracy() == v[j + 1].getAccuracy() &&
                      v[j].getAvgTime() > v[j + 1].getAvgTime()) swapIt = true;
             if (swapIt) { User tmp = v[j]; v[j] = v[j + 1]; v[j + 1] = tmp; }
         }
     cout << "\n========== 正确率排行榜 ==========" << endl;
     cout << "名次  用户名        做题数  正确率    平均用时" << endl;
     for (int i = 0; i < (int)v.size(); i++)
         cout << i + 1 << "\t" << v[i].getName() << "\t\t"
              << v[i].getTotalQuestions() << "\t"
              << (int)(v[i].getAccuracy()) << "%\t\t"
              << v[i].getAvgTime() << " 秒" << endl;
 }
 // ---- 排行榜二：平均用时升序（用时相同比正确率高者靠前）----
 void UserManager::showTimeRank()
 {
     if (userList.size() == 0) { cout << "还没有任何用户数据。" << endl; return; }
     vector<User> v = userList;
     for (int i = 0; i < (int)v.size() - 1; i++)
         for (int j = 0; j < (int)v.size() - 1 - i; j++)
         {
             bool swapIt = false;
             if (v[j].getAvgTime() > v[j + 1].getAvgTime()) swapIt = true;
             else if (v[j].getAvgTime() == v[j + 1].getAvgTime() &&
                      v[j].getAccuracy() < v[j + 1].getAccuracy()) swapIt = true;
             if (swapIt) { User tmp = v[j]; v[j] = v[j + 1]; v[j + 1] = tmp; }
         }
     cout << "\n========== 平均用时排行榜（越快越靠前）==========" << endl;
     cout << "名次  用户名        做题数  平均用时    正确率" << endl;
     for (int i = 0; i < (int)v.size(); i++)
         cout << i + 1 << "\t" << v[i].getName() << "\t\t"
              << v[i].getTotalQuestions() << "\t"
              << v[i].getAvgTime() << " 秒\t\t"
              << (int)(v[i].getAccuracy()) << "%" << endl;
 }
 // ---- 查看自己的两个名次 ----
 void UserManager::showMyRank(const string& name)
 {
     int me = findIndex(name);
     if (me < 0) { cout << "当前用户不在用户表中。" << endl; return; }
     vector<User> v = userList;
     int accRank = 1, timeRank = 1;
     for (int i = 0; i < (int)v.size(); i++)
     {
         if (i == me) continue;
         // 别人比我正确率高，或者相同正确率但用时更短 → 我排后面
         if (v[i].getAccuracy() > v[me].getAccuracy() ||
             (v[i].getAccuracy() == v[me].getAccuracy() &&
              v[i].getTotalQuestions() > 0 && v[me].getTotalQuestions() > 0 &&
              v[i].getAvgTime() < v[me].getAvgTime()))
             accRank++;
         // 别人比我平均用时短，或者相同用时但正确率更高 → 我排后面
         if (v[i].getAvgTime() < v[me].getAvgTime() ||
             (v[i].getAvgTime() == v[me].getAvgTime() &&
              v[i].getAccuracy() > v[me].getAccuracy()))
             timeRank++;
     }
     cout << "\n===== 我的排名 =====" << endl;
     cout << "用户名：" << name << endl;
     cout << "累计做题：" << userList[me].getTotalQuestions() << " 题，答对 "
          << userList[me].getTotalCorrect() << " 题，正确率 "
          << (int)userList[me].getAccuracy() << " %" << endl;
     cout << "累计用时：" << userList[me].getTotalTime() << " 秒，平均每题 "
          << userList[me].getAvgTime() << " 秒" << endl;
     cout << "正确率排名：第 " << accRank << " 名（共 " << v.size() << " 人）" << endl;
     cout << "用时排名：  第 " << timeRank << " 名（共 " << v.size() << " 人）" << endl;
 }
