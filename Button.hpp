// Button.hpp - a clickable rectangle with a text label
#ifndef BUTTON_HPP
#define BUTTON_HPP
#include <string>
#include <SFML/Graphics.hpp>

class Button {
private:
    std::string label;
    float x;           // top-left corner of the button, in pixels
    float y;
    float width;  //width height = size of the button
    float height;
    sf::Color color;
    bool enabled;      // a disabled button is grey and ignores clicks

public:
    Button();
    Button(const std::string& text, float px, float py, float w, float h, const sf::Color& buttonColor);

    bool contains(float px, float py) const; //asks if this x,y point is inside the button
    bool contains(const sf::Vector2f& point) const;   // same question, with a point
    bool isClicked(const sf::Event& event) const; 
    void draw(sf::RenderWindow& window, const sf::Font& font) const;//draws the button

    void setEnabled(bool value);
    bool isEnabled() const;
    std::string getLabel() const;
};
#endif