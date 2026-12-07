//This cpp file will contains the ray-Trinagle intersection tests, to see if it is correct
//will also focus on performance aswell

//The method:
//check if ray intersects plane in which triangle lies: use normal of plane
// then check to see t value. if t_value < 0, plane behind, so we dont care
//if so, check if point in triangle, -> use the dot product thing 

#include <cmath>
#include <Vector3.h>
#include "../include/geometry/triangle.h"
#include "../include/geometry/Ray.h"

bool ray_plane_intersection(Vector3 Normal, Ray ray, Vec3 point_on_plane) {
	Vector3 vec = point_on_plane - ray.origin;
	Real dot_product = Normal.dot_product(ray.direction);
	return (Normal.dot_product(vec) / dot_product);
}

bool ray_triangle_intersects(Triangle triangle, Ray ray) {
	//need to first check if it intersect plane at all
	//
	Real dot_product = triangle.getNormal().dot_product(ray.direction);
	if (std::abs(dot_product) <= 1e-6) {return false;}
	//Now need to get value of t for which ray intersects plane containing triangle
	//
	t_intersection = ray_plane_intersection(ray.getNormal(), ray, triangle.getPoint());
	if (t_intersection < 0) { return false;} //This means the plane containing triangle is behind camera which u cant see triangle

	Vector3 p = ray.origin + (ray.direction * t_intersection);

	//Now check if point P lies in plane:
	N1 = (triangle.getB() - triangle.getA()) * (p - triangle.getA());
	N2 = (triangle.getC() - triangle.getB()) * (p - triangle.getB());
	N3 = (triangle.getA() - triangle.getC()) * (p - triangle.getC());

	Vector3 normals[3] = { N1, N2, N3 };
	for (int i = 0; i < 3; ++i) {
		Real dot_product = triangle.getNormal().dot_product(normals[i])
			if (dot_product < 0) { return false }; //if there it at least just one vector, pointing in direction opposite ish, p doesnt lie in triangle
	}

	return true;
}

//need to generate a random triangles
//render them and mesure time taken to do so
//