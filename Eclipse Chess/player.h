#pragma once
#include <string>
#include "piece.h"

class player {

public:
    string name;
    COLOR pcolor;
    void init(string n, COLOR c);
    string getname() const;
    COLOR getcolor() const;
};
