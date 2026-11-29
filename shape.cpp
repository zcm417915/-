#include "shape.h"
 #include <cmath>
 #define PI 3.1415926
 // ----------------三角形 合法性校验----------------
 bool Triangle::isValid(double x,double y,double z)
 {
     return (x>0 && y>0 && z>0 && (x+y>z) && (x+z>y) && (y+z>x));
 }
 Triangle::Triangle(double a1,double b1,double c1)
 {
     if(isValid(a1,b1,c1))
     {
         a=a1; b=b1; c=c1;
     }
     else
     {
         //非法三边强制改为合法3,4,5直角三角形
         a=3;b=4;c=5;
     }
 }
 double Triangle::getArea()
 {
     double p=(a+b+c)/2;
     return sqrt(p*(p-a)*(p-b)*(p-c));
 }
 double Triangle::getPerimeter(){return a+b+c;}
 void Triangle::showQuestion(){cout<<"三角形，三边："<<a<<" "<<b<<" "<<c<<endl;}
 string Triangle::getType(){return "三角形";}
 Shape* Triangle::clone(){return new Triangle(a,b,c);}
 // 长方形
 double Rectangle::getArea(){return w*h;}
 double Rectangle::getPerimeter(){return 2*(w+h);}
 void Rectangle::showQuestion(){cout<<"长方形，宽="<<w<<" 高="<<h<<endl;}
 string Rectangle::getType(){return "长方形";}
 Shape* Rectangle::clone(){return new Rectangle(w,h);}
 //正方形
 double Square::getArea(){return len*len;}
 double Square::getPerimeter(){return 4*len;}
 void Square::showQuestion(){cout<<"正方形，边长="<<len<<endl;}
 string Square::getType(){return "正方形";}
 Shape* Square::clone(){return new Square(len);}
 //圆形
 double Circle::getArea(){return PI*r*r;}
 double Circle::getPerimeter(){return 2*PI*r;}
 void Circle::showQuestion(){cout<<"圆形，半径="<<r<<endl;}
 string Circle::getType(){return "圆形";}
 Shape* Circle::clone(){return new Circle(r);}
 //梯形 修复周长
 double Trapezoid::getArea(){return (up+down)*h/2.0;}
 double Trapezoid::getPerimeter(){return up+down+left+right;}
 void Trapezoid::showQuestion()
 {
     cout<<"梯形，上底="<<up<<" 下底="<<down<<" 高="<<h
         <<" 左腰="<<left<<" 右腰="<<right<<endl;
 }
 string Trapezoid::getType(){return "梯形";}
 Shape* Trapezoid::clone(){return new Trapezoid(up,down,h,left,right);}
 // Record三大法则：构造、拷贝、赋值、析构
 Record::Record(Shape* p,double a,double p2,bool ok)
 {
     if(p!=0) pShape = p->clone();
     else pShape = 0;
     ansArea = a;
     ansPeri = p2;
     isRight = ok;
 }
 Record::Record(const Record &other)
 {
     if(other.pShape !=0) pShape = other.pShape->clone();
     else pShape = 0;
     ansArea = other.ansArea;
     ansPeri = other.ansPeri;
     isRight = other.isRight;
 }
 Record& Record::operator=(const Record &other)
 {
     if(this == &other) return *this;
     if(pShape != 0) delete pShape;
     if(other.pShape !=0) pShape = other.pShape->clone();
     else pShape = 0;
     ansArea = other.ansArea;
     ansPeri = other.ansPeri;
     isRight = other.isRight;
     return *this;
 }
 Record::~Record()
 {
     if(pShape !=0) delete pShape;
     pShape = 0;
 }
 void Record::showRecord()
 {
     cout << "图形：" << pShape->getType()
          << " 你的答案：面积" << ansArea << " 周长" << ansPeri
          << " 正确面积：" << pShape->getArea()
          << " 正确周长：" << pShape->getPerimeter()
          << " 答题结果：" << (isRight?"正确":"错误") << endl;
 }
 bool Record::saveToFile(fstream &fs)
 {
     string t = pShape->getType();
     fs << t << " " << pShape->getArea() << " " << pShape->getPerimeter()
        << " " << ansArea << " " << ansPeri << " " << isRight << endl;
     return true;
 }
 bool Record::loadFromFile(fstream &fs)
 {
     string type;
     double sArea,sPeri,aArea,aPeri;
     bool ok;
     fs >> type >> sArea >> sPeri >> aArea >> aPeri >> ok;
     if(!fs) return false;
     Shape* p = 0;
     if(type == "三角形") p = new Triangle(3,4,5);
     else if(type == "长方形") p = new Rectangle(2,3);
     else if(type == "正方形") p = new Square(2);
     else if(type == "圆形") p = new Circle(2);
     else if(type == "梯形") p = new Trapezoid(2,4,3,1.5,1.5);
     if(pShape !=0) delete pShape;
     pShape = p;
     ansArea = aArea;
     ansPeri = aPeri;
     isRight = ok;
     return true;
 }
