#include "shape.h"
 #include <cstdlib>
 #include <ctime>
 #include <cmath>
 #include <iostream>
 #include <vector>
 using namespace std;
 //实验五模板函数
 template <typename T>
 void printVector(const vector<T>& v)
 {
     for(int i = 0; i < v.size(); i++)
     {
         cout << "下标" << i << " ";
     }
     cout << endl;
 }
 Shape* createRandomShape()
 {
     int type = rand()%5;
     double num1,num2,num3;
     switch(type)
     {
         case 0:
             num1 = rand()%10+1; num2=rand()%10+1; num3=rand()%10+1;
             return new Triangle(num1,num2,num3);
         case 1:
             num1 = rand()%10+1; num2=rand()%10+1;
             return new Rectangle(num1,num2);
         case 2:
             num1 = rand()%10+1;
             return new Square(num1);
         case 3:
             num1 = rand()%10+1;
             return new Circle(num1);
         case 4:
             num1 = rand()%10+1; num2=rand()%10+1; num3=rand()%5+1;
             return new Trapezoid(num1,num2,num3,1.5,1.5);
         default:
             return new Square(2);
     }
 }
 void saveAllRecord(vector<Record>& recList)
 {
     fstream fs;
     fs.open("record.txt",ios::out);
     if(!fs)
     {
         cout << "文件打开失败！" << endl;
         return;
     }
     for(int i=0;i<recList.size();i++)
     {
         recList[i].saveToFile(fs);
     }
     fs.close();
 }
 void loadAllRecord(vector<Record>& recList)
 {
     fstream fs;
     fs.open("record.txt",ios::in);
     if(!fs)
     {
         cout << "暂无历史文件" << endl;
         return;
     }
     Record r;
     while(r.loadFromFile(fs))
     {
         recList.push_back(r);
     }
     fs.close();
 }
 void menu()
 {
     cout << "\n====小学生几何题库系统====" << endl;
     cout << "1. 开始练习（随机出题）" << endl;
     cout << "2. 回看所有做过的题目" << endl;
     cout << "3. 删除指定一条答题记录" << endl;
     cout << "4. 清空全部答题记录" << endl;
     cout << "0. 退出程序" << endl;
     cout << "==========================" << endl;
     cout << "请输入选择：";
 }
 int main()
 {
     srand((unsigned int)time(0));
     vector<Record> recordList;
     loadAllRecord(recordList);
     int op;
     while(true)
     {
         menu();
         cin >> op;
         cin.clear();
         cin.ignore(1000,'\n');
         if(op == 0)
         {
             saveAllRecord(recordList);
             break;
         }
         else if(op == 1)
         {
             int total;
             cout << "\n请输入本次要练习多少道题目：";
             cin >> total;
             cin.clear();
             cin.ignore(1000,'\n');
             int rightCnt = 0;
             for(int i=0; i<total; i++)
             {
                 cout << "\n-----第" << i+1 << "题-----" << endl;
                 Shape* p = createRandomShape();
                 p->showQuestion();
                 double inArea,inPeri;
                 cout << "请输入你算出的面积：";
                 cin >> inArea;
                 cout << "请输入你算出的周长：";
                 cin >> inPeri;
                 bool ok = (fabs(inArea - p->getArea()) < 0.01 && fabs(inPeri - p->getPerimeter()) <0.01);
                 if(ok) rightCnt++;
                 Record r(p, inArea, inPeri, ok);
                 delete p;
                 recordList.push_back(r);
                 if(ok) cout << "太棒啦！这一题答对咯！\n";
                 else
                 {
                     cout << "很可惜答错啦！正确面积："<<r.pShape->getArea()<<" ，正确周长："<<r.pShape->getPerimeter()<<endl;
                 }
             }
             cout << "\n====本次练习成绩汇总====" << endl;
             cout << "一共"<<total<<"题，答对"<<rightCnt<<"题" << endl;
             cout << "正确率：" << 100.0*rightCnt/total << " %" << endl;
             saveAllRecord(recordList);
         }
         else if(op == 2)
         {
             cout << "\n====回看所有答题记录====" << endl;
             if(recordList.empty())
             {
                 cout << "还没有做过题目哦！" << endl;
                 continue;
             }
             for(int i=0;i<recordList.size();i++)
             {
                 cout << "第" << i+1 << "条记录：" << endl;
                 recordList[i].showRecord();
             }
             printVector(recordList);
         }
         else if(op == 3)
         {
             if(recordList.empty())
             {
                 cout << "暂无记录可以删除！"<<endl;
                 continue;
             }
             int idx;
             cout << "输入要删除第几条记录：";
             cin >> idx;
             idx--;
             if(idx >=0 && idx < recordList.size())
             {
                 recordList.erase(recordList.begin() + idx);
                 cout << "删除成功！"<<endl;
                 saveAllRecord(recordList);
             }
             else
             {
                 cout << "序号非法！"<<endl;
             }
         }
         else if(op == 4)
         {
             recordList.clear();
             cout << "全部记录已清空！"<<endl;
             saveAllRecord(recordList);
         }
         else
         {
             cout << "输入错误，请重新选择！" << endl;
         }
     }
     cout << "程序结束" << endl;
     return 0;
 }
