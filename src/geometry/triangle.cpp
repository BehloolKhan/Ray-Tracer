#include <Vector3.h>
#include "../../include/geometry/triangle.h"

Triangle::Triangle(Vector3 A_, Vector3 B_, Vector3 C_) : A(A_), B(B_), C(C_){
	calculateNormal();
}

void Triangle::calculateNormal() {
	Vector3 a = B - A;
	Vector3 b = C - A;
	this->Normal = a * b; //cross product
}

Vector3 Triangle::getNormal() {
	return this->Normal;
}

Vector3 Triangle::getPoint() {
	return this->A;
}

Vector3 Triangle::getA() {
	return this->A;
}

Vector3 Triangle::getB() {
	return this->B;
}

Vector3 Triangle::getC() {
	return this->C;
}