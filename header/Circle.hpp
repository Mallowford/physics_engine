#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
#include "imgui.h"
#include "imgui-SFML.h"
#include <vector>

#define wWidth 1280
#define wHeight 720

#define gravityLoss 0.20f
#define gravity 0.1f
#define horizontalAirResistance 0.01f
#define circleSegments 32

class Circle { // Object for now, changing to entity later on
    private:
        float circleRadius;
        float speedX;
        float speedY;
        float circleGravity;
        sf::CircleShape shapeObject;
    public:
        // Circle() = delete;
        // Circle(int speedX, int speedY) = delete;
        // Circle(const std::vector<float>& colors) = delete;
        // Circle(const std::vector<uint8_t>& colors) = delete;
        // Circle(int radius = delete);
        // Circle(int radius, int speedX, int speedY = delete);
        // Circle(int radius, int speedX, int speedY, const std::vector<float>& colors) = delete;
        Circle(int radius, int speedX, int speedY, const std::vector<uint8_t>& colors) {
            if (colors.size() < 2) {
                throw std::runtime_error("Invalid Color Size Input");
            };
            circleRadius = radius;
            shapeObject = sf::CircleShape(radius, circleSegments);
            shapeObject.setFillColor(sf::Color(colors.at(0), colors.at(1), colors.at(2)));
            this->speedX = speedX;
            this->speedY = speedY;
        };
        void setPosition(float x, float y) {
            shapeObject.setPosition({x, y});
        };
        ~Circle() = default;

        void update() {
            shapeObject.setPosition({shapeObject.getPosition().x + speedX, shapeObject.getPosition().y + speedY + circleGravity});
            circleGravity += gravity;
            if (speedX != 0) {
                speedX = (speedX > 0.0f) ? (speedX - horizontalAirResistance) : (speedX + horizontalAirResistance);
            };
            if (fabs(speedX) - 0.005 < 0.0) {
                speedX = 0.0f;
            };

            if (shapeObject.getPosition().x <= 0) {
                shapeObject.setPosition({0, shapeObject.getPosition().y});
                speedX *= -1;
            };
            if (shapeObject.getPosition().y <= 0) {
                shapeObject.setPosition({shapeObject.getPosition().x, 0});
                speedY *= -1;
            };
            if (shapeObject.getPosition().x + shapeObject.getGlobalBounds().size.x >= (float)wWidth) {
                shapeObject.setPosition({(float)wWidth - shapeObject.getGlobalBounds().size.x, shapeObject.getPosition().y});
                speedX *= -1;
            };
            if (shapeObject.getPosition().y + shapeObject.getGlobalBounds().size.y >= (float)wHeight) {
                circleGravity = -circleGravity * (1 - gravityLoss);
                shapeObject.setPosition({shapeObject.getPosition().x, (float)wHeight - shapeObject.getGlobalBounds().size.y});
                // if ()
            };
        };
        sf::Vector2f getPositionCenter() const {
            sf::FloatRect shape = shapeObject.getGlobalBounds();
            float x = shapeObject.getPosition().x + (circleRadius);
            float y = shapeObject.getPosition().y + (circleRadius);
            // Get Top-Left Corner
            // Add Radius
            sf::Vector2f ret(x, y);
            return ret;
        };
        float getRadius() const {
            return circleRadius;
        };
        sf::CircleShape getDraw() {
            return shapeObject;
        };

        void updateSpeedX(float x) {
            this->speedX = x;
        };
        void updateSpeedY(float y) {
            this->speedY = y;
        };
    // private:
};