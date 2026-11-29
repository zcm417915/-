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
     virtual void showQuestion() = 0;
     virtual string getType() = 0;
     virtual Shape* clone() = 0;
     virtual ~Shape(){}
 };
 class Triangle : public Shape
 {
 private:
     double a,b,c;
     bool isValid(double x,double y,double z);
 public:
     Triangle(double a1=1,double b1=1,double c1=1);
     double getArea();
     double getPerimeter();
     void showQuestion();
     string getType();
     Shape* clone();
     double getA(){return a;}
     double getB(){return b;}
     double getC(){return c;}
 };
 class Rectangle : public Shape
 {
 private:
     double w,h;
 public:
     Rectangle(double w1=1,double h1=1):w(w1),h(h1){}
     double getArea();
     double getPerimeter();
     void showQuestion();
     string getType();
     Shape* clone();
     double getW(){return w;}
     double getH(){return h;}
 };
 class Square : public Shape
 {
 private:
     double len;
 public:
     Square(double l1=1):len(l1){}
     double getArea();
     double getPerimeter();
     void showQuestion();
     string getType();
     Shape* clone();
     double getLen(){return len;}
 };
 class Circle : public Shape
 {
 private:
     double r;
 public:
     Circle(double r1=1):r(r1){}
     double getArea();
     double getPerimeter();
     void showQuestion();
     string getType();
     Shape* clone();
     double getR(){return r;}
 };
 class Trapezoid : public Shape
 {
 private:
     double up,down,h,left,right;
 public:
     Trapezoid(double u=1,double d=2,double hh=1,double l=1.5,double ri=1.5):up(u),down(d),h(hh),left(l),right(ri){}
     double getArea();
     double getPerimeter();
     void showQuestion();
     string getType();
     Shape* clone();
     double getUp(){return up;}
     double getDown(){return down;}
     double getH(){return h;}
     double getLeft(){return left;}
     double getRight(){return right;}
 };
 class Record
 {
 public:
     Shape* pShape;
     double ansArea;
     double ansPeri;
     bool isRight;
 public:
     Record(Shape* p=0,double a=0,double p2=0,bool ok=false);
     Record(const Record &other);
     Record& operator=(const Record &other);
     void showRecord();
     bool saveToFile(fstream &fs);
     bool loadFromFile(fstream &fs);
     virtual ~Record();
 };
 #endif
