#include <iostream>
#include <SFML/Graphics.hpp>
#include "imgui.h"
#include "imgui-SFML.h"
#include <vector>

#include "../header/Circle.hpp"

bool isColliding(const Circle& c1, const Circle& c2);

int main(int argc, char* argv[]) {
    // const int wWidth = 1280;
    // const int wHeight = 720;
    sf::RenderWindow window(sf::VideoMode({wWidth, wHeight}), "SFML Works!");
    window.setFramerateLimit(60);

    if (!ImGui::SFML::Init(window)) {
        std::cout << "Error: ImGui::SFML::Init()\n";
        return 1;
    };

    sf::Clock deltaClock;

    ImGui::GetStyle().ScaleAllSizes(2.0f);
    ImGui::GetIO().FontGlobalScale = 2.0f;
    
    // float circleRadius = 50;
    // float circleSpeedX = 8.0f;
    // float circleSpeedY = gravity;
    // float circleGravity = 0; // The Impact of Gravity on the Circle
    // const float gravityLoss = 0.20f;
    // float circleRadius_2 = 64;
    // int circleSegments_2 = 32;
    // float circleSpeedX_2 = 1.0f;
    // float circleSpeedY_2 = 0.5f;

    // bool drawCircle = true;
    // bool drawText = false;

    // sf::CircleShape circle(circleRadius, circleSegments);
    // sf::CircleShape circle_2(circleRadius, circleSegments);
    // circle.setPosition({ 10.0f, 10.0f });
    // circle_2.setPosition({ 800.0f, 300.0f });

    std::vector<Circle> objects;
    objects.emplace_back(32, 5, 0, std::vector<uint8_t>{255, 0, 0});
    objects.emplace_back(32, 8, 0, std::vector<uint8_t>{0, 128, 255});
    objects.at(1).setPosition(800, 30);    

    sf::Font myFont;
    if (!myFont.openFromFile("../assets/Roboto.ttf")) {
        std::cout << "Error opening font\n";
        return -1;
    };

    sf::Text text(myFont, "Sample Text", 24);
    text.setPosition({0, wHeight - (float)text.getCharacterSize()});
    char displayString[255] = "Sample Text";

    while (window.isOpen()) {
        while (auto event = window.pollEvent()) {
            ImGui::SFML::ProcessEvent(window, *event);

            if (event->is<sf::Event::Closed>()) {
                window.close();
            };

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                std::cout << "Key Pressed with Code " << int(keyPressed->scancode) << "\n";
                if (keyPressed->scancode == sf::Keyboard::Scancode::X) {
                    // circleSpeedX *= -1.0f;
                };
            };
        };

        ImGui::SFML::Update(window, deltaClock.restart());

        ImGui::Begin("Window Title");
        ImGui::Text("Window Text!");
        // ImGui::Checkbox("Draw Circle", &drawCircle);
        // ImGui::SameLine();
        // ImGui::Checkbox("Draw Text", &drawText);
        // ImGui::SliderFloat("Radius", &circleRadius, 0.0f, 300.0f);
        // ImGui::SliderFloat("Speed X", &circleSpeedX, -2.0f, 2.0f);
        // ImGui::SliderFloat("Speed Y", &circleSpeedY, -2.0f, 2.0f);
        // ImGui::SliderInt("Sides", &circleSegments, 3, 64);
        // ImGui::ColorEdit3("Color Circle", c);
        ImGui::InputText("Text", displayString, 255);
        if (ImGui::Button("Set Text")) {
            text.setString(displayString);
        };
        // ImGui::SameLine();
        // if (ImGui::Button("Reset Circle")) {
        //     circle.setPosition({0, 0});
        //     circleSpeedX = 8.0f;
        // };
        ImGui::End();
        /*
            // circle_2.setPointCount(circleSegments_2);
            // circle_2.setRadius(circleRadius_2);

            // circle.setFillColor(sf::Color(uint8_t(c[0]*255), uint8_t(c[1]*255), uint8_t(c[2]*255)));
            // circle_2.setFillColor(sf::Color(255, 0, 0));

            // circle.setPosition({circle.getPosition().x + circleSpeedX, circle.getPosition().y + circleSpeedY + circleGravity});
            // circleGravity += gravity;
            // if (circleSpeedX != 0) {
            //     circleSpeedX = (circleSpeedX > 0.0f) ? (circleSpeedX - horizontalAirResistance) : (circleSpeedX + horizontalAirResistance);
            // };
            // if (fabs(circleSpeedX) - 0.005 < 0.0) {
            //     circleSpeedX = 0.0f;
            // };
            // circle_2.setPosition({circle_2.getPosition().x + circleSpeedX_2, circle_2.getPosition().y + circleSpeedY_2});

            // if (circle_2.getPosition().x <= 0) {
            //     circle_2.setPosition({0, circle_2.getPosition().y});
            //     circleSpeedX_2 *= -1;
            // };
            // if (circle_2.getPosition().y <= 0) {
            //     circle_2.setPosition({circle_2.getPosition().x, 0});
            //     circleSpeedY_2 *= -1;
            // };
            // if (circle_2.getPosition().x + circle_2.getGlobalBounds().size.x >= wWidth) {
            //     circle_2.setPosition({wWidth - circle_2.getGlobalBounds().size.x, circle_2.getPosition().y});
            //     circleSpeedX_2 *= -1;
            // };
            // if (circle_2.getPosition().y + circle_2.getGlobalBounds().size.y >= wHeight) {
            //     circle_2.setPosition({circle_2.getPosition().x, wHeight - circle_2.getGlobalBounds().size.y});
            //     circleSpeedY_2 *= -1;
            // };
        */

        for (int i = 0; i < objects.size(); i++) {
            objects.at(i).update();
        };
        for (int i = 0; i < objects.size() - 1; i++) {
            for (int j = i + 1; j < objects.size(); j++) {
                // std::cout << i << "\t" << j << "\n";
                if (isColliding(objects.at(i), objects.at(j))) {
                    std::cout << "Collision!\n";
                };
            };
        };

        
        window.clear();
        // if (drawCircle) {
            // window.draw(circle);
            // window.draw(circle_2);
        // };
        for (int i = 0; i < objects.size(); i++) {
            window.draw(objects.at(i).getDraw());
        };
        // if (drawText) {
        //     window.draw(text);
        // };
        ImGui::SFML::Render(window);
        window.display();
    };

    return 0;
};

bool isColliding(const Circle& c1, const Circle& c2) {
    sf::Vector2f pos1 = c1.getPositionCenter();
    sf::Vector2f pos2 = c2.getPositionCenter();
    float dx = (pos1.x - pos2.x);
    float dy = (pos1.y - pos2.y);
    float totalRadius = c1.getRadius() + c2.getRadius();
    float dist = std::sqrt( (dx * dx) + (dy * dy) ) ;
    // std::cout << dist << "\t" << "\n";
    if (dist <= (totalRadius)) {
        return true;
    };

    return false;
};
