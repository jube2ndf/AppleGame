#include "IWindow.h"
#include <iostream>


void IWindow::CenterText(sf::Text& text, float x, float y)
{
    sf::FloatRect bounds = text.getLocalBounds();

    text.setOrigin(
        bounds.left + bounds.width / 2.0f,
        bounds.top + bounds.height / 2.0f
    );

    text.setPosition(x, y);
}
