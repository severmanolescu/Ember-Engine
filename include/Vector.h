#pragma once

struct Vector2;
struct Vector3;

struct Vector2 {
	int x;
	int y;

	Vector2() : x(0), y(0) {}

	Vector2(int x, int y) : x(x), y(y) {}

	Vector2 operator+(const Vector2 &other) {
		return Vector2(x + other.x, y + other.y);
	}

	Vector2 operator-(const Vector2& other) {
		return Vector2(x - other.x, x + other.y);
	}

	Vector2 operator*(const int &n) {
		return Vector2(x * n, y * n);
	}

	Vector2 operator/(const int& n) {
		return Vector2(x / n, y / n);
	}

	void operator=(const Vector2& other) {
		x = other.x;
		y = other.y;
	}

	void operator=(const Vector3& other);
};

struct Vector3 {
	int x;
	int y;
	int z;

	Vector3() : x(0), y(0), z(0) {}

	Vector3(int x, int y, int z) : x(x), y(y), z(z) {};

	Vector3 operator+(const Vector3& other) {
		return Vector3(x + other.x, y + other.y, z + other.z);
	}

	Vector3 operator-(const Vector3& other) {
		return Vector3(x - other.x, y - other.y, z - other.z);
	}

	Vector3 operator*(const int& n) {
		return Vector3(x * n, y * n, z * n);
	}

	Vector3 operator/(const int& n) {
		return Vector3(x / n, y / n, z / n);
	}

	void operator=(const Vector3& other) {
		x = other.x;
		y = other.y;
		z = other.z;
	}

	void operator=(const Vector2& other);
};

inline void Vector2::operator=(const Vector3& other) {
	x = other.x;
	y = other.y;
}

inline void Vector3::operator=(const Vector2& other) {
	x = other.x;
	y = other.y;
	z = 0;
}