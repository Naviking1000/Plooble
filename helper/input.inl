bool CurrentKeyState[sf::Keyboard::KeyCount];

bool KeyHeld(sf::Keyboard::Scancode Key)
{
    return CurrentKeyState[(int)Key];
}

void SetKey(sf::Keyboard::Scancode Key, bool down)
{
    CurrentKeyState[(int)Key] = down;
}
