#include "shape.h"
 #include <cmath>
 #include <sstream>
 #define PI 3.1415926
 static string numStr(double v)
 {
     ostringstream oss;
     oss << v;
     return oss.str();
 }
 // ==================== Triangle ====================
 bool Triangle::isValid(double x, double y, double z)
 {
     return (x > 0 && y > 0 && z > 0 && (x + y > z) && (x + z > y) && (y + z > x));
 }
 Triangle::Triangle()
 {
     a = 3; b = 4; c = 5;
 }
 Triangle::Triangle(double a1, double b1, double c1)
 {
     if (isValid(a1, b1, c1)) { a = a1; b = b1; c = c1; }
     else { a = 3; b = 4; c = 5; }
 }
 double Triangle::getA() { return a; }
 double Triangle::getB() { return b; }
 double Triangle::getC() { return c; }
 bool Triangle::setA(double x)
 {
     if (!isValid(x, b, c)) return false;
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
     return sqrt(p * (p - a) * (p - b) * (p - c));
 }
 double Triangle::getPerimeter() { return a + b + c; }
 string Triangle::getType() { return "三角形"; }
 string Triangle::getQuestionText()
 {
     return "三角形，三边：" + numStr(a) + " " + numStr(b) + " " + numStr(c);
 }
 void Triangle::showQuestion() { cout << getQuestionText() << endl; }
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
 // ==================== Ellipse ====================
 Ellipse::Ellipse(double a1, double b1) : a(a1), b(b1) {}
 double Ellipse::getArea() { return PI * a * b; }
 double Ellipse::getPerimeter()
 {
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
 // ==================== 从文件读出一个图形对象 ====================
 Shape* loadShape(ifstream& in)
 {
     string code;
     if (!(in >> code)) return 0;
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
 // ==================== Record ====================
 Record::Record(Shape* p, double ua, double up, bool aOk, bool pOk)
 {
     id = 0;
     if (p != 0)
     {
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
 }
 Record::Record(const Record& other)
 {
     id = other.id;
     pShape = (other.pShape != 0) ? other.pShape->clone() : 0;
     stdArea = other.stdArea; stdPeri = other.stdPeri;
     userArea = other.userArea; userPeri = other.userPeri;
     areaOk = other.areaOk; periOk = other.periOk;
     questionText = other.questionText;
 }
 Record& Record::operator=(const Record& other)
 {
     if (this == &other) return *this;
     if (pShape != 0) { delete pShape; pShape = 0; }
     id = other.id;
     pShape = (other.pShape != 0) ? other.pShape->clone() : 0;
     stdArea = other.stdArea; stdPeri = other.stdPeri;
     userArea = other.userArea; userPeri = other.userPeri;
     areaOk = other.areaOk; periOk = other.periOk;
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
          << " 答题结果：" << (isCorrect() ? "正确" : "错误") << endl;
 }
 bool Record::saveToFile(ofstream& out)
 {
     if (pShape == 0) return false;
     pShape->saveData(out);
     out << stdArea << " " << stdPeri << " "
         << userArea << " " << userPeri << " "
         << (areaOk ? 1 : 0) << " " << (periOk ? 1 : 0) << endl;
     return true;
 }
 bool Record::loadFromFile(ifstream& in)
 {
     Shape* p = loadShape(in);
     if (p == 0) return false;
     double sArea, sPeri, aArea, aPeri;
     int aOk, pOk;
     if (!(in >> sArea >> sPeri >> aArea >> aPeri >> aOk >> pOk))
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
     questionText = p->getQuestionText();
     return true;
 }
 // ==================== QuizBank ====================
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
 void QuizBank::addRecord(const Record& r)
 {
     recordList.push_back(r);
     recordList[recordList.size() - 1].setId((int)recordList.size());
 }
 void QuizBank::showAll()
 {
     if (recordList.size() == 0) { cout << "暂无做过的题目记录。" << endl; return; }
     cout << "题库【" << bankName << "】共 " << recordList.size() << " 条记录：" << endl;
     for (int i = 0; i < (int)recordList.size(); i++)
     {
         cout << "[" << i << "] ";
         recordList[i].showRecord();
     }
 }
 void QuizBank::showWrong()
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
 bool QuizBank::removeAt(int idx)
 {
     if (idx < 0 || idx >= (int)recordList.size()) return false;
     recordList.erase(recordList.begin() + idx);
     return true;
 }
 bool QuizBank::removeRecord(int idx)
 {
     if (idx < 0 || idx >= (int)recordList.size()) return false;
     recordList.erase(recordList.begin() + idx);
     for (int i = 0; i < (int)recordList.size(); i++)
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
 double QuizBank::getAverage()
 {
     if (recordList.size() == 0) return 0;
     return (double)getRightCount() / recordList.size();
 }
 void QuizBank::calcAnswer(Shape* p, double& area, double& peri)
 {
     area = p->getArea();
     peri = p->getPerimeter();
 }
 int QuizBank::addQuestion(Shape* p)
 {
     Record r(p, 0, 0, false, false);
     addRecord(r);
     return getCount();
 }
 bool QuizBank::findById(int id)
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
 bool QuizBank::findByType(const string& type)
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
 bool QuizBank::judgeArea(Shape* p, double ans)
 {
     double t = p->getArea();
     double tol = 0.01 * fabs(t)+0.05;
     return fabs(ans - t) <= tol;
 }
 bool QuizBank::judgePeri(Shape* p, double ans)
 {
     double t = p->getPerimeter();
     double tol = 0.01 * fabs(t)+0.05;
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
 void QuizBank::saveManualToFile(const string& fileName)
 {
     ofstream out(fileName.c_str());
     if (!out) return;
     for (int i = 0; i < (int)manualList.size(); i++)
         manualList[i]->saveData(out);
     out.close();
 }
 void QuizBank::loadManualFromFile(const string& fileName)
 {
     ifstream in(fileName.c_str());
     if (!in) return;
     while (1)
     {
         Shape* p = loadShape(in);
         if (p == 0) break;
         manualList.push_back(p);
     }
     in.close();
 }
