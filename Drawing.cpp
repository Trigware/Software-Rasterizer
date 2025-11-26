#include "Drawing.h"
#include <iostream>
#include <algorithm>

Color::Color(uint32_t hexNumber) {
	a = (hexNumber >> 24) & 0xFF;
	r = (hexNumber >> 16) & 0xFF;
	g = (hexNumber >> 8) & 0xFF;
	b = hexNumber & 0xFF;
}

uint32_t* Drawing::frameBuffer = nullptr;
float Drawing::fieldOfView = 60;
float Drawing::zNear = 0.1, Drawing::zFar = 1000;

const float Math::PI = 3.141592653592;

void Drawing::ClearBuffer() {
	delete[] frameBuffer;
	frameBuffer = new uint32_t[windowWidth * windowHeight]();
}

void Drawing::SetPixel(Vec2I coord, Color color) {
	if (!coord.ScreenCoordValid()) return;
	int bufferIndex = coord.y * windowWidth + coord.x;
	frameBuffer[bufferIndex] = color.ConvertToNum();
}

bool Vec2I::ScreenCoordValid() {
	return x >= 0 && y >= 0 && x < Drawing::windowWidth && y < Drawing::windowHeight;
}

Vec2I Vec2I::S(float x, float y) {
	uint32_t resultX = Drawing::windowWidth / 2 * (x + 1), resultY = Drawing::windowHeight / 2 * (y + 1);
	return Vec2I(resultX, resultY);
}

float Vec3F::operator[](int componentIndex) const {
	switch (componentIndex) {
		case 0: return x;
		case 1: return y;
		case 2: return z;
		default: std::cerr << "Attempting to access a vector3 component with an invalid index!" << std::endl;
	}
}

float& Vec3F::operator[](int componentIndex) {
	switch (componentIndex) {
		case 0: return x; break;
		case 1: return y; break;
		case 2: return z; break;
		default: std::cerr << "Attempting to modify a vector3 component with an invalid index!" << std::endl;
	}
}

std::ostream& operator<<(std::ostream& os, const Vec2I& vec) {
	os << "(" << vec.x << "x+" << vec.y << "y)";
	return os;
}

std::ostream& operator<<(std::ostream& os, const Vec3F vec) {
	os << "(" << vec.x << "x+" << vec.y << "y+" << vec.z << "z)";
	return os;
}

std::ostream& operator<<(std::ostream& os, const Triangle& triangle) {
	os << "Triangle[A: " << triangle.A << ", B: " << triangle.B << " C: " << triangle.C << "]";
	return os;
}

std::ostream& operator<<(std::ostream& os, const LineSegment& lineSegment) {
	os << "Line[A: " << lineSegment.A << ", B: " << lineSegment.B << "]";
	return os;
}

void Drawing::DrawInit() {
	Cuboid cube(Vec3F(350, 500, 10), Vec3F(10, 10, 10));
	Triangle(Vec2I::S(-0.5, -0.75), Vec2I::S(0.2, 0.3), Vec2I::S(0.75, 0.65)).Fill(Color(0xFF0000));
}

void Triangle::Fill(Color fill) {
	std::array<Vec2I, 3> verticesSortByY = GetSortedVertexYArray();
	Vec2I topVertex = verticesSortByY[0], middleVertex = verticesSortByY[1], bottomVertex = verticesSortByY[2];
	Vec2I triangleSplitVertex = Vec2I(0, middleVertex.y);
	float triangleYProgress = Math::inverse_lerp(topVertex.y, bottomVertex.y, middleVertex.y);
	if (topVertex.y == bottomVertex.y) triangleYProgress = 0;
	triangleSplitVertex.x = Math::lerp(Math::min(topVertex.x, bottomVertex.x), Math::max(topVertex.x, bottomVertex.x), triangleYProgress);

	Triangle upperTriangle = Triangle(topVertex, middleVertex, triangleSplitVertex);
	upperTriangle.DrawHalf(fill);
	Triangle bottomTriangle = Triangle(bottomVertex, middleVertex, triangleSplitVertex);
	bottomTriangle.DrawHalf(fill);
}

void Triangle::DrawHalf(Color fill) {
	if (A.y == B.y && B.y == C.y) { LineSegment(Vec2I(Math::min({A.x,B.x,C.x}), A.y), Vec2I(Math::max({A.x,B.y,C.y}), A.y)).Draw(fill); return; }
	int direction = Math::sign(B.y - A.y);
	for (int y = A.y; y != B.y + direction; y += direction) {
		float yProgress = Math::inverse_lerp(A.y, B.y, y);
		int currentXABSegment = Math::lerp(A.x, B.x, yProgress), currentXACSegment = Math::lerp(A.x, C.x, yProgress);
		int leftX = Math::min(currentXABSegment, currentXACSegment), rightX = Math::max(currentXABSegment, currentXACSegment);
		for (int x = leftX; x <= rightX; x++) Drawing::SetPixel(Vec2I(x, y), fill);
	}
}

void Triangle::DrawOutline(Color outline) {
	LineSegment(A, B).Draw(outline);
	LineSegment(A, C).Draw(outline);
	LineSegment(B, C).Draw(outline);
}

std::array<Vec2I, 3> Triangle::GetSortedVertexYArray() {
	std::array<Vec2I, 3> vertices = {A, B, C};
	std::sort(vertices.begin(), vertices.end(), [](const Vec2I& a, const Vec2I& b){
		return a.y < b.y;
	});
	return vertices;
}

std::array<Vec2I, 2> LineSegment::GetLinePointsSortedFromX() {
	if (A.x < B.x) return {A,B};
	return {B,A};
}

void LineSegment::Draw(Color color) {
	std::array<Vec2I, 2> points = GetLinePointsSortedFromX();
	int lowerX = points[0].x, upperX = points[1].x;
	int previousY = points[0].y;
	for (int x = lowerX; x <= upperX; x++) {
		float xProgress = Math::inverse_lerp(lowerX, upperX, x);
		int finalY = Math::lerp(points[0].y, points[1].y, xProgress);
		if (lowerX == upperX) finalY = points[1].y;
		int yDirection = Math::sign(finalY - previousY);
		if (yDirection == 0) yDirection = 1;

		for (int y = previousY; y != finalY + yDirection; y += yDirection) {
			Vec2I pixelCoords = Vec2I(x, y);
			Drawing::SetPixel(pixelCoords, color);
		}
		previousY = finalY;
	}
}

Cuboid::Cuboid(Vec3F transformPosition, Vec3F transformScale) : position(transformPosition), scale(transformScale) {
	points = std::array<Vec3F, 8>();
	for (int i = 0; i < 8; i++) {
		Vec3F addedPointPosition = position;
		for (int bitIndex = 0; bitIndex < axisCount; bitIndex++) {
			if (((i >> bitIndex) & 1) == 1) addedPointPosition[bitIndex] += scale[bitIndex];
		}
		points[i] = addedPointPosition;
		std::cout << addedPointPosition << std::endl;
	}
}