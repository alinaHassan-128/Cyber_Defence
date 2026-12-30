#include "Button.hpp"

Button::Button()
    : label(""), x(0.f), y(0.f), width(100.f), height(40.f),
      color(sf::Color(0, 229, 255)), enabled(true) {}

Button::Button(const std::string& text, float px, float py, float w, float h, const sf::Color& buttonColor)
    : label(text), x(px), y(py), width(w), height(h),
      color(buttonColor), enabled(true) {}

bool Button::contains(float px, float py) const
{
    return px >= x && px <= x + width && py >= y && py <= y + height;
}
// same question as above, but the point comes as one SFML position
bool Button::contains(const sf::Vector2f& point) const
{
    return contains(point.x, point.y);
}

// checks if this event a left mouse click inside the button
bool Button::isClicked(const sf::Event& event) const
{
    if (!enabled)
        return false;

    const sf::Event::MouseButtonPressed* press = event.getIf<sf::Event::MouseButtonPressed>();
    if (press == nullptr)
        return false;                       // not a mouse click at all

    if (press->button != sf::Mouse::Button::Left)
        return false;                       // right or middle click

    return contains(static_cast<float>(press->position.x), static_cast<float>(press->position.y));
}

void Button::draw(sf::RenderWindow& window, const sf::Font& font) const
{
    // where is the mouse? if it is over the button, highlight it
    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
    bool hover = enabled && contains(mouse);

    sf::Color fillColor(18, 26, 46);
    sf::Color borderColor = color;
    sf::Color textColor = color;

    if (!enabled)
    {
        fillColor = sf::Color(26, 36, 62);
        borderColor = sf::Color(45, 62, 100);
        textColor = sf::Color(130, 145, 175);
    }
    else if (hover)
    {
        fillColor = color;
        textColor = sf::Color(10, 14, 26);
    }

    sf::RectangleShape box(sf::Vector2f(width, height));
    box.setPosition(sf::Vector2f(x, y));
    box.setFillColor(fillColor);
    box.setOutlineColor(borderColor);
    box.setOutlineThickness(2.f);
    window.draw(box);

    // the label, centered inside the box
    sf::Text text(font, label, 20);
    text.setFillColor(textColor);

    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(sf::Vector2f(bounds.position.x + bounds.size.x / 2.f,
                                bounds.position.y + bounds.size.y / 2.f));
    text.setPosition(sf::Vector2f(x + width / 2.f, y + height / 2.f));
    window.draw(text);
}

void Button::setEnabled(bool value) { enabled = value; }
bool Button::isEnabled() const { return enabled; }
std::string Button::getLabel() const { return label; }