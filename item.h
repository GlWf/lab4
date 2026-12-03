#include <iostream>
#include <string>
#include <vector>
#include <iterator>
#include <algorithm>

class Point {
  private:
    int x;
    int y;
    int membership;

  public:

    /***********************************************/
    Point(int px, int py) {
      x = px;
      y = py;
      membership = 0;
    }

    /***********************************************/
    void dump(std::string prefix) {
      std::cout << prefix << "point (" << x << "," << y << ")" << std::endl;
    }

    friend std::ostream &operator << (std::ostream &os, const Point &p) {
      return os << "contains: point (" << p.x << "," << p.y << ")" << std::endl;
    }

    int get_x(void) const {return x;}
    int get_y(void) const {return y;}

    void incr_membership (void) {membership++;}
    int  get_membership (void) const {return membership;}

    /*
    bool check() {
      if (p.membership > 1) {
        return true;
      }

      else {
        return false;
      }
    }
    */
};

/*****************************************************************************/
class Rect {
  private:
    int top, left, right, bottom;

  public:

    /***********************************************/
    Rect(int x1, int y1, int x2, int y2) {
      if (x1 <= x2) {
        left = x1;
        right = x2;
      }
      else {
        left = x2;
        right = x1;
      }
      if (y1 <= y2) {
        bottom = y1;
        top = y2;
      }
      else {
        top = y1;
        bottom = y2;
      }
    }

    /***********************************************/
    bool contains(Point& p)
    {
        bool retval = false;
        int px = p.get_x();
        int py = p.get_y();
        if (px >= left && px <= right && py >= bottom && py <= top) {
          p.incr_membership();
          retval = true;
        }
        return retval;
    }

    /***********************************************/
    void dump(std::string prefix) {
      std::cout << prefix << "rect  (" << left << "," << bottom \
                << ") - (" << right << "," << top << ")" << std::endl;
    }
};

class Command {
  public:
    char op;
    int x1 = 0, y1 = 0, x2 = 0, y2 = 0;
    bool valid = true;

    /***********************************************/
  friend std::istream &operator >> (std::istream &is, Command &cmd) {
    if (!(is >> cmd.op)) return is;
    std::string line;
    if (cmd.op == 's') {
      getline(std::cin, line); // забрать весь мусор до конца строки
      is.setstate(std::ios::eofbit);
      cmd.valid = false;
    }
    else if (cmd.op == 'p') {
      is >> cmd.x1 >> cmd.y1;
      }
    else if (cmd.op == 'r') {
      is >> cmd.x1 >> cmd.y1 >> cmd.x2 >> cmd.y2;
    }
    else {
      getline(std::cin, line); // забрать весь мусор до конца строки
      cmd.valid = false;
    }
    return is;
  }
};