const auto onClose = [&window](const sf::Event::Closed&)
{
    window.close();
};

const auto onKeyPressed = [&window](const sf::Event::KeyPressed& keyPressed)
{
	SetKey(keyPressed.scancode, true);
};

const auto onKeyReleased = [&window](const sf::Event::KeyReleased& keyPressed)
{
	SetKey(keyPressed.scancode, true);
};
