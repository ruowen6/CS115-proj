/* Button (class)
 *
 * Program author
 * Name: Ruowen Liu
 * Student number: 152273523
 * UserID: fvruli
 * E-Mail: ruowen.liu@tuni.fi
 * Feedback language (fi/en): en
 *
 * Notes about the program and it's implementation:
 *
 * */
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
