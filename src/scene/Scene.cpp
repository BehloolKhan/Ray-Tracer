#include "../../include/scene/Scene.h"
#include "../../include/geometry/Sphere.h"
#include <vector>
#include "../../include/scene/Light.h"
#include "../../include/scene/ChildLights.h"
#include <iostream>
#include <limits>
#include <cmath>
#include "../../include/geometry/ListSpheres.h"
#include <string>
#include <fstream>
#include "json.hpp"

typedef nlohmann::json json;

//method to compute the average of two extreme co-ordinates
//
float average(float x, float y) {
	return ((x+y)/2);
}

void Scene::setUpSpheres() {


	int numberSpheres;
	std::cout << "What is the number of spheres?: ";
	std::cin >> numberSpheres;

	for (int i = 1; i <= numberSpheres; ++i) {
		//grabbing co-ordinates
		//
		float x, y, z;
		std::cout << "Enter the x, y and z co-ordinates of the centre of your sphere and use space to seperate them: ";

		std::cin >> x;
		std::cin >> y;
		std::cin >> z;

		//getting radius
		//
		float radius;
		std::cout << "Enter the radius of sphere " << i << ": ";
		std::cin >> radius;

		//getting the color values
		int R, G, B;
		std::cout << "Enter the format of the color in the form of R G B where each val between 0-255: ";
		std::cin >> R;
		std::cin >> G;
		std::cin >> B;

		//getting the specular value for spheres
		//
		int specular_;
		std::cout << "Enter the specular factor for given sphere: ";
		std::cin >> specular_;

		//getting the reflectiveness of sphere
		//
		float reflection_;
		std::cout << "Enter reflective value - from 0.0 to 1.0: ";
		std::cin >> reflection_;

		spheresCollection.spheres.push_back(Sphere(Vec3(x, y, z), radius, std::tuple<int, int, int>(R, G, B), specular_, reflection_));
	}
}

void Scene::setUpLights() {
	int numberLights;
	std::cout << "What is the number of point light sources and the number of different directional lights you have: ";
	std::cin >> numberLights;

	for (int i = 1; i <= numberLights; ++i) {
		//getting type
		//
		std::string type;
		std::cout << "Enter the type of light : point or directional: ";
		std::cin >> type;

		float intensity;
		std::cout << "Enter the intensity of point/directional light";
		std::cin >> intensity;

		float x, y, z; //co-ordinates used to store either direction of light or co-ordinates of source point of light

		if (type == "point") {
			//getting position of point light:
			//
			std::cout << "Enter the co-ordinates of the position of point light source and make sure to have a space between them: ";
		}
		else {
			//getting direction of unique directional light:
			//
			std::cout << "Enter the co-ordinates of the unique directional light: ";
		}

		std::cin >> x;
		std::cin >> y;
		std::cin >> z;

		if (type == "point") {
			Lights.push_back(new PointLight(type, intensity, Vec3(x, y, z)));
		}
		else {
			Lights.push_back(new DirectionalLight(type, intensity, Vec3(x, y, z)));
		}
	}

	float intensity;
	std::cout << "Enter the intensity of ambient light";
	std::cin >> intensity;

	Lights.push_back(new Light("ambient", intensity));
}

void Scene::setUpSpheresFromJson(const char* filePath) {
	std::ifstream file(filePath);
	if (!file.is_open()) {
		std::cerr << "Error: Unable to open JSON file at " << filePath << std::endl;
		return;
	}

	json jsonData;
	file >> jsonData;
	file.close();

	if (jsonData.contains("Spheres") && jsonData["Spheres"].is_array()) {
		for (const auto& sphereData : jsonData["Spheres"]) {
			if (sphereData.contains("location") && sphereData.contains("radius") &&
				sphereData.contains("color") && sphereData.contains("specular") &&
				sphereData.contains("reflective value")) {

				// Extract location
				const auto& location = sphereData["location"];
				float x = location[0].get<float>();
				float y = location[1].get<float>();
				float z = location[2].get<float>();

				// Extract other properties
				float radius = sphereData["radius"].get<float>();

				// Extract color
				const auto& color = sphereData["color"];
				int R = color[0].get<int>();
				int G = color[1].get<int>();
				int B = color[2].get<int>();

				// Extract specular and reflective value
				int specular_ = sphereData["specular"].get<int>();
				float reflection_ = sphereData["reflective value"].get<float>();

				// Add sphere to collection
				spheresCollection.spheres.push_back(Sphere(Vec3(x, y, z), radius, std::tuple<int, int, int>(R, G, B), specular_, reflection_));
			}
		}
	}
}

void Scene::setUpLightsFromJson(const char* filePath) {
	std::ifstream file(filePath);
	if (!file.is_open()) {
		std::cerr << "Error: Unable to open JSON file at " << filePath << std::endl;
		return;
	}

	json jsonData;
	file >> jsonData;
	file.close();

	if (jsonData.contains("Lights") && jsonData["Lights"].is_array()) {
		for (const auto& lightData : jsonData["Lights"]) {
			if (lightData.contains("type") && lightData.contains("intensity")) {
				std::string type = lightData["type"].get<std::string>();
				float intensity = lightData["intensity"].get<float>();

				if (type == "ambient") {
					Lights.push_back(new Light(type, intensity));
				}
				else if (type == "point") {
					if (lightData.contains("location")) {
						const auto& location = lightData["location"];
						float x = location[0].get<float>();
						float y = location[1].get<float>();
						float z = location[2].get<float>();
						Lights.push_back(new PointLight(type, intensity, Vec3(x, y, z)));
					}
				}
				else if (type == "directional") {
					if (lightData.contains("direction")) {
						const auto& direction = lightData["direction"];
						float x = direction[0].get<float>();
						float y = direction[1].get<float>();
						float z = direction[2].get<float>();
						Lights.push_back(new DirectionalLight(type, intensity, Vec3(x, y, z)));
					}
				}
			}
		}
	}
}

void Scene::setUpScene(const char* filePath) {

	//setUpSpheres();
	//setUpLights();
	setUpSpheresFromJson(filePath);
	setUpLightsFromJson(filePath);
	//need to set up the bounding boxes now:
	//
	spheresCollection.setTheMaxDimension(spheresCollection.spheres);
	spheresCollection.sort(spheresCollection.spheres);
	spheresCollection.setBoundingTree(spheresCollection.spheres, spheresCollection.boundingTree, 0, spheresCollection.spheres.size());
}

std::vector<Sphere>& Scene::getSpheres() {
	return spheresCollection.spheres;
}

std::vector<Light*>& Scene::getLights() {
	return Lights;
}

void Scene::setBoundingCenter() {
	float x_min = std::numeric_limits<float>::infinity();
	float x_max = -std::numeric_limits<float>::infinity();

	float y_min = std::numeric_limits<float>::infinity();
	float y_max = -std::numeric_limits<float>::infinity();

	float z_min = std::numeric_limits<float>::infinity();
	float z_max = -std::numeric_limits<float>::infinity();

	for (int i = 0; i < spheresCollection.spheres.size(); i++) {

		//setting the min next
		if (spheresCollection.spheres.at(i).center.x < x_min) {
			x_min = spheresCollection.spheres.at(i).center.x;
		}

		if (spheresCollection.spheres.at(i).center.y < y_min) {
			y_min = spheresCollection.spheres.at(i).center.y;
		}

		if (spheresCollection.spheres.at(i).center.z < z_min) {
			z_min = spheresCollection.spheres.at(i).center.z;
		}

		//setting the max next
		if (spheresCollection.spheres.at(i).center.x > x_max) {
			x_max = spheresCollection.spheres.at(i).center.x;
		}

		if (spheresCollection.spheres.at(i).center.y > y_max) {
			y_max = spheresCollection.spheres.at(i).center.y;
		}

		if (spheresCollection.spheres.at(i).center.z > z_max) {
			z_max = spheresCollection.spheres.at(i).center.z;
		}
	}

	center_public_sphere = Vec3(average(x_min, x_max), average(y_min, y_max), average(z_min, z_max));
}
void Scene::setBoundingRadius() {
	//assume we already have the center of the three spheres;
	//
	std::vector<float> distances;

	for (int i = 0; i < spheresCollection.spheres.size(); ++i) {
		Vec3 sphereToCentre = spheresCollection.spheres.at(i).center - center_public_sphere;
		distances.push_back(sphereToCentre.length() + spheresCollection.spheres.at(i).radius);
	}

	//next we need to find the maximum of the distances
	//
	float max_radius = -std::numeric_limits<float>::infinity();
	for (int i = 0; i < spheresCollection.spheres.size(); ++i) {
		if (spheresCollection.spheres.at(i).radius > max_radius) {
			max_radius = spheresCollection.spheres.at(i).radius;
		}
	}

	boundingSphereRadius = max_radius;
}

bool Scene::makeBoundingSphere() {

	if (!sphereCalculated) {
		setBoundingCenter();
		setBoundingRadius();
		sphereCalculated = true;
	}


	//first we need to do the ratio test
	//
	float total_vol_spheres = 0.0;
	for (int i = 0; i < spheresCollection.spheres.size(); ++i) {
		total_vol_spheres += std::pow(spheresCollection.spheres.at(i).radius, (float)3);
	}

	float total_vol_boundingSpheres = std::pow(boundingSphereRadius, (float)3);

	return ((total_vol_boundingSpheres / total_vol_spheres) <= 1.5);

}

float Scene::getBoundingSphereRadius() {
	return boundingSphereRadius;
}

Vec3& Scene::getBoundingSphereCentre() {
	return center_public_sphere;
}

ListSpheres& Scene::getSpheresCollection() {
	return spheresCollection;
}
