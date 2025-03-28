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

// We do not handle the invalid position in this class.

// Represents the color of a button on the board.
enum class ButtonColor {GREEN, RED};

class Button
{
public:
    // Constructor
    Button();

    // Constructor with specified color.
    // Initialize the button with given color
    Button(ButtonColor color);

    // Destructor
    virtual ~Button();

    // Return the color (GREEN/RED) of the button.
    // Help to handle the abstraction of getSymbol()
    ButtonColor getColor();
    // Return the color symbol (G/R) of the button
    std::string getSymbol();

private:
    // Color of the button.
    ButtonColor color_;
};

#endif // BUTTON_HH
