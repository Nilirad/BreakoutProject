#include "DebugDraw.h"
#include <SFML/Graphics/ConvexShape.hpp>
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/View.hpp>

const float THICC = 0.05f;

sf::Color toSfColor(const b2Color& color, uint8_t alpha = 255) {
	unsigned char r = (uint8_t)(color.r * 255);
	unsigned char g = (uint8_t)(color.g * 255);
	unsigned char b = (uint8_t)(color.b * 255);

	return sf::Color(r, g, b, alpha);
}

DebugDraw::DebugDraw(sf::RenderWindow & window, sf::View & view)
	: mWindow(window)
	, mView(view)
{
}

void DebugDraw::DrawPolygon(const b2Vec2* vertices, int32 vertexCount, const b2Color& color) {
	mWindow.setView(mView);

	sf::ConvexShape polygon;
	polygon.setPointCount(vertexCount);
	polygon.setFillColor(sf::Color::Transparent);
	polygon.setOutlineColor(toSfColor(color));
	polygon.setOutlineThickness(THICC);

	for (int i = 0; i < vertexCount; i++) {
		float x = vertices[i].x;
		float y = vertices[i].y;
		polygon.setPoint(i, sf::Vector2f(x, y));
	}

	mWindow.draw(polygon);
}

void DebugDraw::DrawSolidPolygon(const b2Vec2* vertices, int32 vertexCount, const b2Color& color) {
	mWindow.setView(mView);

	sf::ConvexShape polygon;
	polygon.setPointCount(vertexCount);
	polygon.setFillColor(toSfColor(color, 127));
	polygon.setOutlineColor(toSfColor(color));
	polygon.setOutlineThickness(THICC);

	for (int i = 0; i < vertexCount; i++) {
		float x = vertices[i].x;
		float y = vertices[i].y;
		polygon.setPoint(i, sf::Vector2f(x, y));
	}

	mWindow.draw(polygon);
}

void DebugDraw::DrawCircle(const b2Vec2& center, float32 radius, const b2Color& color) {
	mWindow.setView(mView);

	sf::CircleShape circle(radius);
	circle.setOrigin(radius, radius);
	circle.setPosition(center.x, center.y);
	circle.setFillColor(sf::Color::Transparent);
	circle.setOutlineColor(toSfColor(color));
	circle.setOutlineThickness(THICC);

	mWindow.draw(circle);
}

void DebugDraw::DrawSolidCircle(const b2Vec2& center, float32 radius, const b2Vec2& axis, const b2Color& color) {
	mWindow.setView(mView);

	// Circle
	sf::CircleShape circle(radius);
	circle.setOrigin(radius, radius);
	circle.setPosition(center.x, center.y);
	circle.setFillColor(toSfColor(color, 127));
	circle.setOutlineColor(toSfColor(color));
	circle.setOutlineThickness(THICC);
	mWindow.draw(circle);

	//Axis
	b2Vec2 p = center + radius * axis;
	DrawSegment(center, p, color);
}

void DebugDraw::DrawSegment(const b2Vec2& p1, const b2Vec2& p2, const b2Color& color) {
	mWindow.setView(mView);
	
	sf::Vertex line[]{
		sf::Vertex(sf::Vector2f(p1.x, p1.y), toSfColor(color)),
		sf::Vertex(sf::Vector2f(p2.x, p2.y), toSfColor(color))
	};

	mWindow.draw(line, 2, sf::Lines);
}

void DebugDraw::DrawTransform(const b2Transform& xf) {
	mWindow.setView(mView);
	const float AXIS_SCALE = 0.4f;
	b2Color red(1.f, 0.f, 0.f);
	b2Color green(0.f, 1.f, 0.f);
	b2Vec2 p1 = xf.p;
	b2Vec2 p2;

	p2 = p1 + AXIS_SCALE * xf.q.GetXAxis();
	DrawSegment(p1, p2, red);
	p2 = p1 + AXIS_SCALE * xf.q.GetYAxis();
	DrawSegment(p1, p2, green);
}

void DebugDraw::DrawPoint(const b2Vec2& p, float32 size, const b2Color& color) {
	mWindow.setView(mView);
	size *= 0.05f;
	sf::RectangleShape point(sf::Vector2f(size, size));
	point.setOrigin(size / 2.f, size / 2.f);
	point.setFillColor(toSfColor(color));
	point.setPosition(p.x, p.y);

	mWindow.draw(point);
}

void DebugDraw::DrawString(int x, int y, const char* string, ...) {
}

void DebugDraw::DrawString(const b2Vec2& p, const char* string, ...) {
}

void DebugDraw::DrawAABB(b2AABB* aabb, const b2Color& color) {
}
