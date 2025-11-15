#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <sstream>

using namespace sf;

void updateBranches(int seed);

const int NUM_BRANCHES = 6;
const float BRANCH_SPEED = 150.0f;
Sprite branches[NUM_BRANCHES];

const int NUM_RAIN_DROPS = 500;
Sprite rainDrops[NUM_RAIN_DROPS];
const float RAIN_SPEED = 500.0f;

enum class side
{
    LEFT,
    RIGHT,
    NONE
};
side branchPosition[NUM_BRANCHES];

int main()
{

    VideoMode vm(1920, 1080);
    RenderWindow window(vm, "Timber Man", Style::Fullscreen);

    View view(FloatRect(0, 0, 1920, 1080));
    window.setView(view);

    Texture textureBackground;
    textureBackground.loadFromFile("graphics/background.png");

    Sprite spriteBackground;
    spriteBackground.setTexture(textureBackground);
    spriteBackground.setPosition(0, 0);

    Texture textureTree;
    textureTree.loadFromFile("graphics/tree.png");

    Sprite spriteTree;
    spriteTree.setTexture(textureTree);
    spriteTree.setPosition(810, 0);

    Texture textureBee;
    textureBee.loadFromFile("graphics/bee.png");

    Sprite spriteBee;
    spriteBee.setTexture(textureBee);
    spriteBee.setPosition(0, 800);

    bool beeActive = false;
    float beeSpeed = 0.0f;

    Texture textureCloud;
    textureCloud.loadFromFile("graphics/cloud.png");

    Sprite spriteCloud1;
    Sprite spriteCloud2;
    Sprite spriteCloud3;
    spriteCloud1.setTexture(textureCloud);
    spriteCloud2.setTexture(textureCloud);
    spriteCloud3.setTexture(textureCloud);

    spriteCloud1.setPosition(0, 0);
    spriteCloud2.setPosition(0, 150);
    spriteCloud3.setPosition(0, 300);

    bool cloud1Active = false;
    bool cloud2Active = false;
    bool cloud3Active = false;

    float cloud1Speed = 0.0f;
    float cloud2Speed = 0.0f;
    float cloud3Speed = 0.0f;

    sf::Text messageText;
    sf::Text scoreText;

    Clock clock;
    bool paused = true;
    int score = 0;

    sf::Font font;
    font.loadFromFile("fonts/KOMIKAP_.ttf");

    messageText.setFont(font);
    scoreText.setFont(font);

    messageText.setString("press enter to start!");
    scoreText.setString("Score = 0");

    messageText.setCharacterSize(75);
    scoreText.setCharacterSize(100);

    messageText.setFillColor(Color::White);
    scoreText.setFillColor(Color::White);
    RectangleShape timeBar;
    float timeRemaining = 30.0f;
    float timeBarWidthPerSecond = 10.0f;
    float timeBarStartWidth = 400;
    float timeBarHeight = 80;
    timeBar.setSize(Vector2f(timeBarStartWidth, timeBarHeight));

    FloatRect textRect = messageText.getLocalBounds();

    messageText.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);

    messageText.setPosition(1920 / 2.0f, 1080 / 2.0f);

    scoreText.setPosition(20, 20);

    timeBar.setPosition((1920 / 2.0f) - 200, 1080 - 80);

    Texture textureBranch;
    textureBranch.loadFromFile("graphics/branch.png");
    for (int i = 0; i < NUM_BRANCHES; i++)
    {
        branches[i].setTexture(textureBranch);
        branches[i].setPosition(-2000, -2000);
        branches[i].setOrigin(220, 20);
    }

    Texture texturePlayer;
    texturePlayer.loadFromFile("graphics/player.png");
    Sprite spritePlayer;
    spritePlayer.setTexture(texturePlayer);
    spritePlayer.setPosition(580, 720);

    side playerSide = side::LEFT;

    Texture textureRIP;
    textureRIP.loadFromFile("graphics/rip.png");
    Sprite spriteRIP;
    spriteRIP.setTexture(textureRIP);
    spriteRIP.setPosition(600, 860);

    Texture textureAxe;
    textureAxe.loadFromFile("graphics/axe.png");
    Sprite spriteAxe;
    spriteAxe.setTexture(textureAxe);
    spriteAxe.setPosition(700, 830);

    const float AXE_POSITION_LEFT = 700;
    const float AXE_POSITION_RIGHT = 1075;

    Texture textureLog;
    textureLog.loadFromFile("graphics/log.png");
    Sprite spriteLog;
    spriteLog.setTexture(textureLog);
    spriteLog.setPosition(810, 720);

    bool logActive = false;
    float logSpeedX = 100;
    float logSpeedY = -1500;

    bool acceptInput = false;

    SoundBuffer chopBuffer;
    chopBuffer.loadFromFile("sound/chop.wav");
    Sound chop;
    chop.setBuffer(chopBuffer);

    SoundBuffer deathBuffer;
    deathBuffer.loadFromFile("sound/death.wav");
    Sound death;
    death.setBuffer(deathBuffer);

    SoundBuffer ootBuffer;
    ootBuffer.loadFromFile("sound/out_of_time.wav");
    Sound outOfTime;
    outOfTime.setBuffer(ootBuffer);

    Texture textureRain;
    textureRain.loadFromFile("graphics/rain.png");
    for (int i = 0; i < NUM_RAIN_DROPS; ++i)
    {
        rainDrops[i].setTexture(textureRain);
        rainDrops[i].setPosition(rand() % 1920, rand() % 1080);
        rainDrops[i].setScale(0.01f,0.01f);
        rainDrops[i].setRotation(45);
    }

    srand((unsigned int)time(0));

    while (window.isOpen())
    {
        Event event;

        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
            }
            if(event.type == Event::KeyReleased && !paused)
            {
                acceptInput = true;

                spriteAxe.setPosition(2000, spriteAxe.getPosition().y);
            }
        }

        if (Keyboard::isKeyPressed(Keyboard::Escape))
        {
            window.close();
        }

        if (Keyboard::isKeyPressed(Keyboard::Return))
        {
            paused = false;
            score = 0;

            for(int i = 0; i < NUM_BRANCHES; i++) 
            {
                branchPosition[i] = side::NONE;
            }

            spriteRIP.setPosition(675, 2000);
            spritePlayer.setPosition(580, 720);

            acceptInput = true;
        }

        if(acceptInput)
        {
            if(Keyboard::isKeyPressed(Keyboard::Right))
            {
                playerSide = side::RIGHT;
                score++;
                timeRemaining += (2/score) + .15;

                spriteAxe.setPosition(AXE_POSITION_RIGHT, spriteAxe.getPosition().y);

                spritePlayer.setPosition(1200, spritePlayer.getPosition().y);

                updateBranches(score);

                spriteLog.setPosition(810, spritePlayer.getPosition().y);

                logSpeedX = -5000;
                logActive = true;

                acceptInput = false;

                chop.play();
            }

            if(Keyboard::isKeyPressed(Keyboard::Left))
            {
                playerSide = side::LEFT;
                score++;
                timeRemaining += (2/score) + .15;

                spriteAxe.setPosition(AXE_POSITION_LEFT, spriteAxe.getPosition().y);

                spritePlayer.setPosition(580, spritePlayer.getPosition().y);

                updateBranches(score);

                spriteLog.setPosition(810, spritePlayer.getPosition().y);

                logSpeedX = 5000;
                logActive = true;

                acceptInput = false;

                chop.play();
            }

            if(Keyboard::isKeyPressed(Keyboard::Up))
            {
                spritePlayer.move(0,-10);
            }

            if(Keyboard::isKeyPressed(Keyboard::Down))
            {
                spritePlayer.move(0,10);
            }
        }

        if (!paused)
        {
            Time dt = clock.restart();

            std::stringstream ss;
            ss << "Score: " << score;
            scoreText.setString(ss.str());

            for (int i = 0; i < NUM_BRANCHES; i++)
            {
                float height = i * 150;

                if(branchPosition[i] == side::LEFT)
                {
                    branches[i].setPosition(610, height);

                    branches[i].setOrigin(220, 40);
                    branches[i].setRotation(180);
                }
                else if(branchPosition[i] == side::RIGHT)
                {
                    branches[i].setPosition(1330, height);

                    branches[i].setOrigin(220, 40);
                    branches[i].setRotation(0);
                }
                else 
                {
                    branches[i].setPosition(3000, height);
                }
            }

            if(logActive) 
            {
                spriteLog.setPosition(spriteLog.getPosition().x + (logSpeedX * dt.asSeconds()), spriteLog.getPosition().y + (logSpeedY * dt.asSeconds()));
                
                if(spriteLog.getPosition().x < -100 || spriteLog.getPosition().x > 2000) 
                {
                    logActive = false;

                    spriteLog.setPosition(810, 720);
                }
            }

            if(branchPosition[5] == playerSide)
            {
                paused = true;
                acceptInput = false;

                spriteRIP.setPosition(525, 760);

                spritePlayer.setPosition(2000, 660);

                messageText.setString("SQUISHED");

                FloatRect textRect = messageText.getLocalBounds();

                messageText.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);

                messageText.setPosition(1920 / 2.0f, 1080 / 2.0f);

                scoreText.setPosition(20, 20);

                timeBar.setPosition((1920 / 2.0f) - 200, 1080 - 80);

                death.play();
            }

            timeRemaining -= dt.asSeconds();
            timeBar.setSize(Vector2f(timeBarWidthPerSecond * timeRemaining, timeBarHeight));

            if (timeRemaining <= 0.0f)
            {
                paused = true;
                messageText.setString("Out of time!!");
                FloatRect textRect = messageText.getLocalBounds();

                messageText.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);
                messageText.setPosition(1920 / 2.0f, 1080 / 2.0f);
                outOfTime.play();
            }

            if (!beeActive)
            {
                srand((int)time(0) * 10);
                beeSpeed = (rand() % 200) + 200;

                srand((int)time(0) * 10);
                float height = (rand() % 500) + 500;

                spriteBee.setPosition(2000, height);

                beeActive = true;
            }
            else
            {
                spriteBee.setPosition(spriteBee.getPosition().x - dt.asSeconds() * beeSpeed, spriteBee.getPosition().y);

                if (spriteBee.getPosition().x < 0)
                {
                    spriteBee.setPosition(2000, spriteBee.getPosition().y);
                }
            }

            if (!cloud1Active)
            {
                cloud1Speed = (rand() % 200) + 200;
                spriteCloud1.setPosition(-300 + rand() % 200, rand() % 400);
                cloud1Active = true;
            }
            else
            {
                spriteCloud1.setPosition(spriteCloud1.getPosition().x + dt.asSeconds() * cloud1Speed, spriteCloud1.getPosition().y);

                if (spriteCloud1.getPosition().x > 1920)
                {
                    cloud1Active = false;
                    spriteCloud1.setPosition(-300 + rand() % 200, rand() % 400);
                }
            }

            if (!cloud2Active)
            {
                cloud2Speed = (rand() % 200) + 200;
                spriteCloud2.setPosition(-300 + rand() % 200, rand() % 400);
                cloud2Active = true;
            }
            else
            {
                spriteCloud2.setPosition(spriteCloud2.getPosition().x + dt.asSeconds() * cloud2Speed, spriteCloud2.getPosition().y);

                if (spriteCloud2.getPosition().x > 1920)
                {
                    spriteCloud2.setPosition(-300 + rand() % 200, rand() % 400);
                }
            }

            if (!cloud3Active)
            {
                cloud3Speed = (rand() % 200) + 200;
                spriteCloud3.setPosition(-300 + rand() % 200, rand() % 400);
                cloud3Active = true;
            }
            else
            {
                spriteCloud3.setPosition(spriteCloud3.getPosition().x + dt.asSeconds() * cloud3Speed, spriteCloud3.getPosition().y);

                if (spriteCloud3.getPosition().x > 1920)
                {
                    spriteCloud3.setPosition(-300 + rand() % 200, rand() % 400);
                }
            }

            for (int i = 0; i < NUM_RAIN_DROPS; ++i)
            {
                rainDrops[i].move(300 * dt.asSeconds(), RAIN_SPEED * dt.asSeconds());
                if (rainDrops[i].getPosition().y > 1080)
                {
                    rainDrops[i].setPosition(rand() % 1920-600, rand() % 1080-1080); 
                }
            }


        }

        window.clear();

        window.draw(spriteBackground);

        window.draw(spriteCloud1);
        window.draw(spriteCloud2);
        window.draw(spriteCloud3);

        for (int i = 0; i < NUM_BRANCHES; i++)
        {
            window.draw(branches[i]);
        }

        window.draw(spriteTree);
        window.draw(spritePlayer);
        window.draw(spriteAxe);

        window.draw(spriteLog);

        window.draw(spriteRIP);

        window.draw(spriteBee);

        for (int i = 0; i < NUM_RAIN_DROPS; ++i)
        {
            window.draw(rainDrops[i]);
        }

        window.draw(scoreText);
        window.draw(timeBar);

        if (paused)
        {
            window.draw(messageText);
        }

        window.display();
    }
}

void updateBranches(int seed)
{
    for (int i = NUM_BRANCHES - 1; i > 0; i--)
	{
		branchPosition[i] = branchPosition[i - 1];
	}

	srand((int)time(0) + seed);
	int r = (rand() % 5);
	switch (r)
	{
	case 0:
		branchPosition[0] = side::LEFT;
		break;

	case 1:
		branchPosition[0] = side::RIGHT;
		break;

	default:
		branchPosition[0] = side::NONE;
		break;
	}
}
