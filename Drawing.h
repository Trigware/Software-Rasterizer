#pragma once
#include <cstdint>
#include <vector>
#include <array>
#include <vector>
#include <limits>
#include <iostream>

struct Color {
	uint8_t r, g, b, a;
	Color(uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha = 255) : r(red), g(green), b(blue), a(alpha) {}
	Color(uint32_t hexNumber);
	uint32_t ConvertToNum() { return (a << 24) | (r << 16) | (g << 8) | b; }
};

struct Vec2I {
	int32_t x, y;
	Vec2I(int32_t xCoord, int32_t yCoord) : x(xCoord), y(yCoord) {}
	static Vec2I S(float x, float y); // converts screen coordinates [-1, +1] to Vec2I coordinates
	bool ScreenCoordValid();
	bool operator==(const Vec2I& other) { return x == other.x && y == other.y; }
};

struct Vec3F {
	float x, y, z;
	Vec3F(float xCoord = 0.0, float yCoord = 0.0, float zCoord = 0.0) : x(xCoord), y(yCoord), z(zCoord) {}
	float operator[](int componentIndex) const;
	float& operator[](int componentIndex);
};

struct Drawing {
	static const int windowWidth = 800, windowHeight = 600;
	static float zNear, zFar;
	static uint32_t* frameBuffer;
	static float fieldOfView;
	static void ClearBuffer();
	static void SetPixel(Vec2I coord, Color color);
	static void DrawInit();
};

class Triangle {
public:
	Vec2I A, B, C;
	Triangle(Vec2I pointA, Vec2I pointB, Vec2I pointC) : A(pointA), B(pointB), C(pointC) {}
	void Fill(Color fill);
	void DrawOutline(Color outline);
private:
	void DrawHalf(Color fill);
	std::array<Vec2I, 3> GetSortedVertexYArray();
};

class LineSegment {
public:
	Vec2I A, B;
	LineSegment(Vec2I pointA, Vec2I pointB) : A(pointA), B(pointB) {}
	void Draw(Color color);
private:
	std::array<Vec2I, 2> GetLinePointsSortedFromX();
};

struct Math {
	static const float PI;
	static int min(int a, int b) { return a < b ? a : b; }
	static int max(int a, int b) { return a > b ? a : b; }
	static int min(std::vector<int> numbers) {
		int lowestNumber = std::numeric_limits<int>::max();
		for (int number : numbers) {
			if (number < lowestNumber) lowestNumber = number;
		}
		return lowestNumber;
	}
	static int max(std::vector<int> numbers) {
		int highestNumber = std::numeric_limits<int>::min();
		for (int number : numbers) { if (number > highestNumber) highestNumber = number; }
		return highestNumber;
	}
	static float inverse_lerp(int lowerBound, int upperBound, float result) { return float(result - lowerBound) / (upperBound - lowerBound); }
	static float lerp(int lowerBound, int upperBound, float progress) { return lowerBound + (upperBound - lowerBound) * progress; }
	static int sign(int number) {
		if (number < 0) return -1;
		if (number > 0) return +1;
		return 0;
	}
	static float degree_to_radian(float degree) { return degree * Math::PI / 180.0; }
};

class Cuboid {
public:
	Vec3F position, scale;
	const int axisCount = 3;
	Cuboid(Vec3F transformPosition, Vec3F transformScale);
private:
	std::array<Vec3F, 8> points;
	std::vector<std::pair<int, int>> edges = { {0, 1}, {0, 2}, {0, 4}, {1, 3}, {1, 5}, {2, 3}, {2, 6}, {3, 7}, {4, 5}, {4, 6}, {5, 7}, {6, 7} };
};