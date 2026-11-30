#ifndef SHAPE_H
 #define SHAPE_H
 #include <iostream>
 #include <vector>
 #include <string>
 #include <fstream>
 using namespace std;
 class Shape
 {
 public:
     virtual double getArea() = 0;
     virtual double getPerimeter() = 0;
     virtual string getType() = 0;
     virtual string getQuestionText() = 0;
     virtual void showQuestion() = 0;
     virtual Shape* clone() = 0;
     virtual void saveData(ofstream& out) = 0;
     virtual ~Shape() {}
 };
 Shape* loadShape(ifstream& in);
 class Triangle : public Shape
 {
 private:
     double a, b, c;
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
 class Record
 {
 private:
     int id;
     Shape* pShape;
     double stdArea, stdPeri;
     double userArea, userPeri;
     bool areaOk, periOk;
     string questionText;
 public:
     Record(Shape* p = 0, double ua = 0, double up = 0, bool aOk = false, bool pOk = false);
     Record(const Record& other);
     Record& operator=(const Record& other);
     ~Record();
     void setId(int i);
     int getId();
     Shape* getShape();
     string getQuestionText();
     bool getAreaOk();
     bool getPeriOk();
     bool isCorrect();
     void setUserAnswer(double ua, double up, bool aOk, bool pOk);
     void showRecord();
     bool saveToFile(ofstream& out);
     bool loadFromFile(ifstream& in);
 };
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
     void calcAnswer(Shape* p, double& area, double& peri);
     int addQuestion(Shape* p);
     bool findById(int id);
     bool findByType(const string& type);
     bool judgeArea(Shape* p, double ans);
     bool judgePeri(Shape* p, double ans);
     int addManualQuestion(Shape* p);
     bool removeManualQuestion(int idx);
     bool findManualQuestion(int idx);
     void showManualAll();
     int getManualCount();
     void saveManualToFile(const string& fileName);
     void loadManualFromFile(const string& fileName);
 };
 #endif
