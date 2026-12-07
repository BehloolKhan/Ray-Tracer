//This file will implement the Ray class
//Will have an origin and direction
//origin should be a point, not a vector but we will treat it like one
//

#ifndef RAY_H
#define RAY_H
#include <Vector3.h>

class Ray {
public:
	Vector3 origin;
	Vector3 direction;

	Ray(Vector3 origin_, Vector3 direction_);
};

#endif