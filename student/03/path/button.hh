/*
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
#ifndef BUTTON_HH
#define BUTTON_HH

#include <string>

enum class ButtonColor {GREEN, RED};

class Button
{
public:
    Button();
    Button(ButtonColor color);
    virtual ~Button();
    ButtonColor getColor();
    std::string getSymbol();

private:
    ButtonColor color_;
};

#endif // BUTTON_HH
