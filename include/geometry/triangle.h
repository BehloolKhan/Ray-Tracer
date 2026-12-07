
//defined by its co-ordinates
//normal
//We are using LHS system
//co-ordinates are given in clockwise system
//front : normal points to you
//back: normal points away from you
//although for triangle-Ray intersection, does not matter as long as we stay consistent

#include <Vector3.h>

class Triangle{
private:
	Vector3 A;
	Vector3 B;
	Vector3 C;
	Vector3 Normal;
public:
	Triangle(Vector3 A_, Vector3 B_, Vector3 C_);
	void calculateNormal();
	Vector3 getNormal();
	Vector3 getPoint(); //returns a point on this triangle -> we are going to just return a copy of A
	Vector3 getA();
	Vector3 getB();
	Vector3 getC();
};