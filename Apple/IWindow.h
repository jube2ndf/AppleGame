#pragma once
#include <SFML/Graphics.hpp>
class IWindow
{
public:
    sf::Font font;
    void CenterText(sf::Text& text, float x, float y);
    IWindow() = default;
    virtual ~IWindow() = default;

    // ¬озвращаем std::unique_ptr дл€ автоматического управлени€ пам€тью
    virtual std::unique_ptr<IWindow> UpDate(sf::RenderWindow& window) = 0;
    virtual void Draw(sf::RenderWindow& window) = 0;
};

