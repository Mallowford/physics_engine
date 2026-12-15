#include <iostream>
#include <SFML/Graphics.hpp>
#include "imgui.h"
#include "imgui-SFML.h"

int main(int argc, char* argv[]) {
    const int wWidth = 1280;
    const int wHeight = 720;
    sf::RenderWindow window(sf::VideoMode({wWidth, wHeight}), "SFML Works!");
    window.setFramerateLimit(60);

    if (!ImGui::SFML::Init(window)) {
        std::cout << "Error: ImGui::SFML::Init()\n";
        return 1;
    };

    sf::Clock deltaClock;

    ImGui::GetStyle().ScaleAllSizes(2.0f);
    ImGui::GetIO().FontGlobalScale = 2.0f;

    float c[3] = {0.0f, 1.0f, 1.0f};
    
    float circleRadius = 50;
    int circleSegments = 32;
    float circleSpeedX = 1.0f;
    float circleSpeedY = 0.5f;
    // float circleRadius_2 = 64;
    // int circleSegments_2 = 32;
    // float circleSpeedX_2 = 1.0f;
    // float circleSpeedY_2 = 0.5f;

    bool drawCircle = true;
    bool drawText = true;

    sf::CircleShape circle(circleRadius, circleSegments);
    // sf::CircleShape circle_2(circleRadius, circleSegments);
    circle.setPosition({ 10.0f, 10.0f });
    // circle_2.setPosition({ 800.0f, 300.0f });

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
                    circleSpeedX *= -1.0f;
                };
            };
        };

        ImGui::SFML::Update(window, deltaClock.restart());

        ImGui::Begin("Window Title");
        ImGui::Text("Window Text!");
        ImGui::Checkbox("Draw Circle", &drawCircle);
        ImGui::SameLine();
        ImGui::Checkbox("Draw Text", &drawText);
        ImGui::SliderFloat("Radius", &circleRadius, 0.0f, 300.0f);
        ImGui::SliderFloat("Speed X", &circleSpeedX, -2.0f, 2.0f);
        ImGui::SliderFloat("Speed Y", &circleSpeedY, -2.0f, 2.0f);
        ImGui::SliderInt("Sides", &circleSegments, 3, 64);
        ImGui::ColorEdit3("Color Circle", c);
        ImGui::InputText("Text", displayString, 255);
        if (ImGui::Button("Set Text")) {
            text.setString(displayString);
        };
        ImGui::SameLine();
        if (ImGui::Button("Reset Circle")) {
            circle.setPosition({0, 0});
        };
        ImGui::End();

        circle.setPointCount(circleSegments);
        circle.setRadius(circleRadius);
        // circle_2.setPointCount(circleSegments_2);
        // circle_2.setRadius(circleRadius_2);

        circle.setFillColor(sf::Color(uint8_t(c[0]*255), uint8_t(c[1]*255), uint8_t(c[2]*255)));
        // circle_2.setFillColor(sf::Color(255, 0, 0));

        circle.setPosition({circle.getPosition().x + circleSpeedX, circle.getPosition().y + circleSpeedY});
        // circle_2.setPosition({circle_2.getPosition().x + circleSpeedX_2, circle_2.getPosition().y + circleSpeedY_2});

        if (circle.getPosition().x <= 0) {
            circle.setPosition({0, circle.getPosition().y});
            circleSpeedX *= -1;
        };
        if (circle.getPosition().y <= 0) {
            circle.setPosition({circle.getPosition().x, 0});
            circleSpeedY *= -1;
        };
        if (circle.getPosition().x + circle.getGlobalBounds().size.x >= wWidth) {
            circle.setPosition({wWidth - circle.getGlobalBounds().size.x, circle.getPosition().y});
            circleSpeedX *= -1;
        };
        if (circle.getPosition().y + circle.getGlobalBounds().size.y >= wHeight) {
            circle.setPosition({circle.getPosition().x, wHeight - circle.getGlobalBounds().size.y});
            circleSpeedY *= -1;
        };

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

        // if (auto intersection = circle_2.getGlobalBounds().findIntersection(circle.getGlobalBounds())) {
        //     sf::FloatRect overlap = *intersection;
        //     if (overlap.size.x < overlap.size.y) {
        //         // Horizontal collision
        //         float push = overlap.size.x / 2.0f;
        //         if (circle.getGlobalBounds().position.x < circle_2.getGlobalBounds().position.x) {
        //             circle.move({-push, 0.f});
        //             circle_2.move({push, 0.f});
        //         } else {
        //             circle.move({push, 0.f});
        //             circle_2.move({-push, 0.f});
        //         };
        //         // 3. Swap or invert X velocities
        //         circleSpeedX *= -1;
        //         circleSpeedX_2 *= -1;
        //     } else {
        //         // Vertical collision
        //         float push = overlap.size.y / 2.f;
        //         if (circle.getGlobalBounds().position.y < circle_2.getGlobalBounds().position.y) {
        //             circle.move({0.f, -push});
        //             circle_2.move({0.f, push});
        //         } else {
        //             circle.move({0.f, push});
        //             circle_2.move({0.f, -push});
        //         };
        //         // 3. Swap or invert Y velocities
        //         circleSpeedY *= -1;
        //         circleSpeedY_2 *= -1;
        //     };
        // };


        window.clear();
        if (drawCircle) {
            window.draw(circle);
            // window.draw(circle_2);
        };
        if (drawText) {
            window.draw(text);
        };
        ImGui::SFML::Render(window);
        window.display();
    };

    return 0;
};