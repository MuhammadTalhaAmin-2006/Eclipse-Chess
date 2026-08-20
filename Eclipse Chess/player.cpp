#include "player.h"
void player::init(string n, COLOR c) {
	name = n;
	pcolor = c;
}
COLOR player::getcolor()const {
	return pcolor;
}

string player::getname()const {
	return name;
}
