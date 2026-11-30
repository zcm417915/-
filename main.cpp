#include "shape.h"
 #include <cmath>
 #include <cstdlib>
 #include <ctime>
 Shape* createRandomShape()
 {
     int t = rand() % 6;
     if (t == 0)
     {
         double a = 2 + rand() % 8;
         double b = 2 + rand() % 8;
         double c = 2 + rand() % 8;
         while (!(a + b > c && a + c > b && b + c > a))
             c = 2 + rand() % 8;
         return new Triangle(a, b, c);
     }
     if (t == 1) return new Rectangle(2 + rand() % 8, 2 + rand() % 8);
     if (t == 2) return new Square(2 + rand() % 8);
     if (t == 3) return new Circle(1 + rand() % 9);
     if (t == 4)
     {
         double up = 2 + rand() % 5;
         double diff = 2 + rand() % 6;
         double down = up + diff;
         double h = 2 + rand() % 7;
         double leg = sqrt(h * h + (diff / 2.0) * (diff / 2.0));
         leg = floor(leg * 100 + 0.5) / 100;
         return new Trapezoid(up, down, h, leg, leg);
     }
     double a = 2 + rand() % 6;
     double b = 1 + (rand() % (int)a);
     if (b >= a) b = a - 1;
     return new Ellipse(a, b);
 }
 template <typename T>
 void printVectorIndex(const vector<T>& v)
 {
     if (v.size() == 0) { cout << "（空）" << endl; return; }
     for (int i = 0; i < (int)v.size(); i++)
     {
         if (i > 0) cout << "、";
         cout << "第" << i + 1 << "条";
     }
     cout << endl;
 }
 void saveAllRecord(QuizBank& bank)
 {
     ofstream fs("record.txt");
     if (!fs) { cout << "打开 record.txt 失败，保存失败。" << endl; return; }
     for (int i = 0; i < bank.getCount(); i++)
         bank.getRecord(i).saveToFile(fs);
     fs.close();
 }
 void loadAllRecord(QuizBank& bank)
 {
     ifstream fs("record.txt");
     if (!fs) return;
     while (1)
     {
         Record r;
         if (!r.loadFromFile(fs)) break;
         bank.addRecord(r);
     }
     fs.close();
 }
 void doPractice(QuizBank& bank)
 {
     int n;
     cout << "请输入本次要练习多少道题目：";
     if (!(cin >> n)) { cin.clear(); cin.ignore(1000, '\n'); cout << "输入无效。" << endl; return; }
     if (n <= 0) { cout << "题目数量要大于 0 哦！" << endl; return; }
     if (n > 100) { cout << "一次最多练习 100 道题。" << endl; return; }
     int rightCount = 0;
     for (int i = 1; i <= n; i++)
     {
         cout << "\n========== 第" << i << "题 ==========" << endl;
         Shape* p = createRandomShape();
         p->showQuestion();
         if (p->getType() == "圆形")
             cout << "（圆的面积用 π×半径×半径，周长用 2×π×半径，π 取 3.14 就可以）" << endl;
         else if (p->getType() == "椭圆")
             cout << "（椭圆的面积用 π×长半轴×短半轴，周长和标准答案对比一下就行）" << endl;
         else if (p->getType() == "梯形")
             cout << "（梯形的面积用 (上底+下底)×高÷2，周长是四条边相加）" << endl;
         double inArea, inPeri;
         cout << "请输入你算出的面积：";
         if (!(cin >> inArea)) { cin.clear(); cin.ignore(1000, '\n'); inArea = -1; }
         cout << "请输入你算出的周长：";
         if (!(cin >> inPeri)) { cin.clear(); cin.ignore(1000, '\n'); inPeri = -1; }
         bool aOk = bank.judgeArea(p, inArea);
         bool pOk = bank.judgePeri(p, inPeri);
         if (aOk && pOk) { cout << "太棒啦！这一题答对咯！" << endl; rightCount++; }
         else
         {
             cout << "答错啦！";
             if (!aOk) cout << "面积不对，";
             if (!pOk) cout << "周长不对，";
             cout << "正确答案：面积 " << p->getArea()
                  << "，周长 " << p->getPerimeter() << endl;
         }
         Record r(p, inArea, inPeri, aOk, pOk);
         bank.addRecord(r);
         delete p;
         saveAllRecord(bank);
     }
     cout << "\n=== 本次练习成绩汇总 ===" << endl;
     cout << "一共 " << n << " 题，答对 " << rightCount << " 题，答错 " << n - rightCount << " 题" << endl;
     cout << "正确率：" << (int)(100.0 * rightCount / n) << " %" << endl;
 }
 void doAddManual(QuizBank& bank)
 {
     cout << "请选择题型：1三角形 2长方形 3正方形 4圆形 5梯形 6椭圆 ：";
     int t;
     if (!(cin >> t)) { cin.clear(); cin.ignore(1000, '\n'); cout << "输入无效。" << endl; return; }
     Shape* p = 0;
     if (t == 1)
     {
         double x, y, z;
         cout << "请输入三条边（用空格隔开）：";
         cin >> x >> y >> z;
         cout << "三角形类型：" << Triangle(x, y, z).getTriangleType() << endl;
         p = new Triangle(x, y, z);
     }
     else if (t == 2)
     {
         double w, h;
         cout << "请输入宽和高：";
         cin >> w >> h;
         p = new Rectangle(w, h);
     }
     else if (t == 3)
     {
         double s;
         cout << "请输入边长：";
         cin >> s;
         p = new Square(s);
     }
     else if (t == 4)
     {
         double r;
         cout << "请输入半径：";
         cin >> r;
         p = new Circle(r);
     }
     else if (t == 5)
     {
         double u, d, hh, l, ri;
         cout << "请输入上底 下底 高 左腰 右腰：";
         cin >> u >> d >> hh >> l >> ri;
         p = new Trapezoid(u, d, hh, l, ri);
     }
     else if (t == 6)
     {
         double a, b;
         cout << "请输入长半轴和短半轴：";
         cin >> a >> b;
         p = new Ellipse(a, b);
     }
     else { cout << "题型输入无效。" << endl; return; }
     int id = bank.addManualQuestion(p);
     delete p;
     bank.saveManualToFile("manual.txt");
     cout << "已添加到手动题库，编号为 " << id << "。" << endl;
 }
 void doRemove(QuizBank& bank)
 {
     cout << "删除范围：1.手动题库(按编号) 2.作答记录(按编号) ：";
     int kind;
     if (!(cin >> kind)) { cin.clear(); cin.ignore(1000, '\n'); cout << "输入无效。" << endl; return; }
     if (kind == 1)
     {
         bank.showManualAll();
         if (bank.getManualCount() == 0) return;
         int idx;
         cout << "请输入要删除的题目编号（1-" << bank.getManualCount() << "）：";
         if (!(cin >> idx)) { cin.clear(); cin.ignore(1000, '\n'); cout << "输入无效。" << endl; return; }
         if (bank.removeManualQuestion(idx - 1))
         {
             bank.saveManualToFile("manual.txt");
             cout << "删除成功。" << endl;
         }
         else cout << "编号不合法，删除失败。" << endl;
     }
     else if (kind == 2)
     {
         if (bank.getCount() == 0) { cout << "作答记录为空。" << endl; return; }
         bank.showAll();
         int id;
         cout << "请输入要删除的记录编号（1-" << bank.getCount() << "）：";
         if (!(cin >> id)) { cin.clear(); cin.ignore(1000, '\n'); cout << "输入无效。" << endl; return; }
         if (bank.removeRecord(id - 1))
         {
             cout << "删除成功，剩余 " << bank.getCount() << " 条记录。" << endl;
             saveAllRecord(bank);
         }
         else cout << "编号不合法，删除失败。" << endl;
     }
     else cout << "范围输入无效。" << endl;
 }
 void doFind(QuizBank& bank)
 {
     cout << "查找范围：1.手动题库(按编号) 2.作答记录(按编号) 3.作答记录(按图形类型) ：";
     int kind;
     if (!(cin >> kind)) { cin.clear(); cin.ignore(1000, '\n'); cout << "输入无效。" << endl; return; }
     if (kind == 1)
     {
         if (bank.getManualCount() == 0) { cout << "手动题库为空。" << endl; return; }
         int idx;
         cout << "请输入手动题库中的编号（1-" << bank.getManualCount() << "）：";
         if (!(cin >> idx)) { cin.clear(); cin.ignore(1000, '\n'); cout << "输入无效。" << endl; return; }
         if (!bank.findManualQuestion(idx - 1)) cout << "编号不合法，查找失败。" << endl;
     }
     else if (kind == 2)
     {
         if (bank.getCount() == 0) { cout << "作答记录为空。" << endl; return; }
         int id;
         cout << "请输入作答记录编号（1-" << bank.getCount() << "）：";
         if (!(cin >> id)) { cin.clear(); cin.ignore(1000, '\n'); cout << "输入无效。" << endl; return; }
         bank.findById(id);
     }
     else if (kind == 3)
     {
         if (bank.getCount() == 0) { cout << "作答记录为空。" << endl; return; }
         string type;
         cout << "请输入图形类型（三角形/长方形/正方形/圆形/梯形/椭圆）：";
         cin >> type;
         bank.findByType(type);
     }
     else cout << "范围输入无效。" << endl;
 }
 void doStat(QuizBank& bank)
 {
     cout << "\n===== 分数统计 =====" << endl;
     cout << "做过的题目总数：" << bank.getCount() << " 题" << endl;
     cout << "答对：" << bank.getRightCount() << " 题" << endl;
     cout << "答错（错题）：" << bank.getWrongCount() << " 题" << endl;
     if (bank.getCount() > 0)
         cout << "正确率：" << (int)(100.0 * bank.getRightCount() / bank.getCount()) << " %" << endl;
     cout << "平均分：" << bank.getAverage() << "（满分 1 分/题）" << endl;
 }
 void doShowThisRound(QuizBank& bank, int startIdx)
 {
     if (bank.getCount() <= startIdx) { cout << "本次还没有作答记录。" << endl; return; }
     cout << "本次作答记录（共 " << bank.getCount() - startIdx << " 条）：" << endl;
     for (int i = startIdx; i < bank.getCount(); i++)
     {
         cout << "第" << i - startIdx + 1 << "题 ";
         bank.getRecord(i).showRecord();
     }
     printVectorIndex(bank.getList());
 }
 void doBrowse(QuizBank& bank)
 {
     if (bank.getCount() == 0) { cout << "还没有做过题目，先去练习吧！" << endl; return; }
     int idx = 0;
     int key = -1;
     while (key != 0)
     {
         cout << "\n----- 第 " << idx + 1 << " 题 / 共 " << bank.getCount() << " 题 -----" << endl;
         bank.getRecord(idx).showRecord();
         cout << "[1] 上一题   [2] 下一题   [0] 返回主菜单：";
         if (!(cin >> key)) { cin.clear(); cin.ignore(1000, '\n'); cout << "输入无效。" << endl; key = -1; continue; }
         if (key == 1)
         {
             if (idx > 0) idx--;
             else cout << "已经是第一题啦！" << endl;
         }
         else if (key == 2)
         {
             if (idx < bank.getCount() - 1) idx++;
             else cout << "已经是最后一题啦！" << endl;
         }
         else if (key != 0) cout << "输入无效，请输入 0、1 或 2。" << endl;
     }
 }
 void doSave(QuizBank& bank)
 {
     saveAllRecord(bank);
     cout << "已保存 " << bank.getCount() << " 条作答记录到 record.txt。" << endl;
 }
 void doLoad(QuizBank& bank)
 {
     bank.clearAll();
     loadAllRecord(bank);
     cout << "历史记录读取完成，共 " << bank.getCount() << " 条。" << endl;
     bank.showAll();
 }
 int main()
 {
     srand((unsigned)time(0));
     QuizBank bank("小学生几何题库");
     int startIdx = 0;
     bank.loadManualFromFile("manual.txt");
     loadAllRecord(bank);
     int choice = -1;
     while (choice != 0)
     {
         cout << "\n~~~~~~~~~~ 几何图形题库主菜单 ~~~~~~~~~~" << endl;
         cout << "1.开始答题练习（随机出题）" << endl;
         cout << "2.添加自定义题目【自动添加到手动题库】" << endl;
         cout << "3.删除题目【手动题库/作答记录】" << endl;
         cout << "4.查找题目【手动题库/作答记录】" << endl;
         cout << "5.显示所有手动题库" << endl;
         cout << "6.分数统计" << endl;
         cout << "7.回看本次作答的记录" << endl;
         cout << "8.逐题浏览（可看上一题、下一题）" << endl;
         cout << "9.查看自己的错题" << endl;
         cout << "10.保存做答记录到文件（record.txt）" << endl;
         cout << "11.从文件（record.txt）读取历史做题记录" << endl;
         cout << "0.退出系统" << endl;
         cout << "请输入菜单选择：";
         if (!(cin >> choice)) { cin.clear(); cin.ignore(1000, '\n'); cout << "输入无效，请输入数字。" << endl; continue; }
         if (choice == 1) { startIdx = bank.getCount(); doPractice(bank); }
         else if (choice == 2) doAddManual(bank);
         else if (choice == 3) doRemove(bank);
         else if (choice == 4) doFind(bank);
         else if (choice == 5) bank.showManualAll();
         else if (choice == 6) doStat(bank);
         else if (choice == 7) doShowThisRound(bank, startIdx);
         else if (choice == 8) doBrowse(bank);
         else if (choice == 9) bank.showWrong();
         else if (choice == 10) doSave(bank);
         else if (choice == 11) doLoad(bank);
         else if (choice == 0)
         {
             saveAllRecord(bank);
             bank.saveManualToFile("manual.txt");
             cout << "作答记录和手动题库已保存，感谢使用，再见！" << endl;
         }
         else cout << "输入无效，请输入 0-11。" << endl;
     }
     return 0;
 }
