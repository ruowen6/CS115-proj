#include "button.hh"

Button::Button()
{
}

Button::Button(ButtonColor color):
    color_(color)
{
}

Button::~Button()
{
}

ButtonColor Button::getColor()
{
    return color_;
}

std::string Button::getSymbol()
{
    if (color_ == ButtonColor::GREEN){return "G";}
    return "R";
}
