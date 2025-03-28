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
#ifndef BUTTON_HH
#define BUTTON_HH

#include <string>

// We do not handle the invalid position in this class.

// Represents the color of a button on the board.
enum class ButtonColor {GREEN, RED};

class Button
{
public:
    /**
     * @brief Button - Constructor
     */
    Button();

    /**
     * @brief Button - Constructor with specified color.
     * Initialize the button with given color
     * @param color is the specific color of the button we want to create
     */
    Button(ButtonColor color);

    /**
     * @brief ~Button - Destructor
     */
    virtual ~Button();

    /**
     * @brief getColor tells the color of this button
     * (Helps to handle the abstraction of getSymbol())
     * @return the color (GREEN/RED) of the button.
     */
    ButtonColor getColor();

    /**
     * @brief getSymbol tells the color symbol (G/R) of this button
     * @return G for GREEN button or R for RED button
     */
    std::string getSymbol();

private:
    /**
     * @brief color_ stores color of the current button
     */
    ButtonColor color_;
};

#endif // BUTTON_HH
