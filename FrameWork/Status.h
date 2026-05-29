#pragma once

#include "include.h"


struct Stat
{
	int hp;
	int maxHp;
	double attack;
	int ap;
	int maxAp;
	int gold;
	int def;

	Stat(int hp_, int maxHp_, int atk_, int ap_, int maxAp_, int gold_ = 0, int def_=0)
		: hp(hp_), maxHp(maxHp_), attack(atk_), ap(ap_), maxAp(maxAp_), gold(gold_), def(def_){
	}
	Stat() : hp(5), maxHp(5), attack(1), ap(5), maxAp(10), gold(0), def(0) {} //±âº»°ª
};