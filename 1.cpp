#include "item.h"

using namespace std;

/******************************************************************************/
int main() {

  cout << "Enter commands:" << endl;
  cout << "  p <x> <y> - enter point" << endl;
  cout << "  r <x1> <y1> <x2> <y2> - enter rectangle" << endl;
  cout << "  s - stop entering values" << endl;
  cout << endl;

  vector<Point> points;
  vector<Rect> rects;
/*
  for (;;) {
    int x1, y1, x2, y2;
    char op;
    string line;
    cin >> op;
    if (op == 's') {
      getline(cin, line); // забрать весь мусор до конца строки
      cout << "end of input..." << endl;
      break;
    }
    else if (op == 'p') {
      cin >> x1 >> y1;
      cout << "point: " << x1 << " " << y1 << endl;
      //copy_n(istream_iterator<Point>(cin), 1, points.end());
      points.push_back(Point(x1, y1));
    }
    else if (op == 'r') {
      cin >> x1 >> y1 >> x2 >> y2;
      cout << "rect:  " << x1 << " " << y1 << " " << x2 << " " << y2 << endl;
      //copy_n(istream_iterator<Rect>(cin), 1, rects.end());
      rects.push_back(Rect(x1, y1, x2, y2));
    }
    else {
      getline(cin, line); // забрать весь мусор до конца строки
      cout << "unknown command" << endl;
    }
  }
*/

  vector<Command> all_cmds;
  vector<Command> point_cmds;
  vector<Command> rect_cmds;

  /* Все команды */

  copy(
        istream_iterator<Command>(cin),
        istream_iterator<Command>(),
        back_inserter(all_cmds)
      );

  /* Команды точек */

  copy_if(
           all_cmds.begin(),
           all_cmds.end(),
           back_inserter(point_cmds),
           [](const Command &c) { return c.valid && c.op == 'p'; }
         );

 /* Команды прямоугольников */

  copy_if(
           all_cmds.begin(),
           all_cmds.end(),
           back_inserter(rect_cmds),
           [](const Command &c) { return c.valid && c.op == 'r'; }
         );

  /**********************************/

  transform(
             point_cmds.begin(),
             point_cmds.end(),
             back_inserter(points),
             [](const Command &c) { return Point{c.x1, c.y1}; }
           );

  transform(
             rect_cmds.begin(),
             rect_cmds.end(),
             back_inserter(rects),
             [](const Command &c) { return Rect{c.x1, c.y1, c.x2, c.y2}; }
           );

  //vector<Point> include_points;

  #if 0
  for (unsigned int i = 0; i < points.size(); i++){
    points[i].dump("");
    for (unsigned int j = 0; j < rects.size(); j++){
        rects[j].dump("  ");
        rects[j].contains(points[i]);
    }
  }
  #else

  for_each(points.begin(), points.end(), [&rects](Point &p) {
    p.dump("  ");
    for_each(rects.begin(), rects.end(), [&p](Rect &r) {
        r.dump("    ");
        r.contains(p);
    });
  });
  #endif

  cout << "\nresults:" << endl;
  /*
  for_each(points.begin(), points.end(), [](Point &p) {
    if (p.membership > 1) {
      p.dump("contains: ");
    }
  });
  */

  copy_if(points.begin(),
          points.end(),
          ostream_iterator<Point>(cout, "\n"),
          [](const Point &p) {return (p.get_membership() > 1);}
         );
  return 0;
}
