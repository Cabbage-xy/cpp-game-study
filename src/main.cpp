#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cmath>

// 敌人类
class Enemy
{
public:
    Enemy(float screenWidth, float screenHeight)
    {
        // 随机选择敌人进入屏幕的边界
        int edge = std::rand() % 4; // 0: 上, 1: 右, 2: 下, 3: 左
        
        float posX, posY;
        float dirX, dirY;
        
        switch (edge)
        {
        case 0: // 上方进入
            posX = static_cast<float>(std::rand() % static_cast<int>(screenWidth));
            posY = -50.f;
            dirX = (static_cast<float>(std::rand() % 200) - 100) / 100.f; // -1 到 1
            dirY = 1.f;
            break;
        case 1: // 右侧进入
            posX = screenWidth + 50.f;
            posY = static_cast<float>(std::rand() % static_cast<int>(screenHeight));
            dirX = -1.f;
            dirY = (static_cast<float>(std::rand() % 200) - 100) / 100.f;
            break;
        case 2: // 下方进入
            posX = static_cast<float>(std::rand() % static_cast<int>(screenWidth));
            posY = screenHeight + 50.f;
            dirX = (static_cast<float>(std::rand() % 200) - 100) / 100.f;
            dirY = -1.f;
            break;
        case 3: // 左侧进入
            posX = -50.f;
            posY = static_cast<float>(std::rand() % static_cast<int>(screenHeight));
            dirX = 1.f;
            dirY = (static_cast<float>(std::rand() % 200) - 100) / 100.f;
            break;
        }
        
        // 归一化方向向量，确保移动速度一致
        float length = std::sqrt(dirX * dirX + dirY * dirY);
        if (length > 0)
        {
            dirX /= length;
            dirY /= length;
        }
        
        square.setSize(sf::Vector2f(30.f, 30.f));
        square.setFillColor(sf::Color::Red);
        square.setPosition(sf::Vector2f(posX, posY));
        direction = sf::Vector2f(dirX, dirY);
        speed = 3.f; // 统一的移动速率
    }
    
    void update()
    {
        square.move(direction * speed);
    }
    
    void draw(sf::RenderWindow& window)
    {
        window.draw(square);
    }
    
    sf::FloatRect getBounds() const
    {
        return square.getGlobalBounds();
    }
    
    bool isOutOfBounds(float screenWidth, float screenHeight)
    {
        sf::Vector2f pos = square.getPosition();
        return pos.x < -100.f || pos.x > screenWidth + 100.f || 
               pos.y < -100.f || pos.y > screenHeight + 100.f;
    }
private:
    sf::RectangleShape square;
    sf::Vector2f direction;
    float speed;
};

// 玩家类
class Player
{
public:
    Player(float screenWidth, float screenHeight)
    {
        circle.setRadius(30.f);
        circle.setFillColor(sf::Color::Green);
        circle.setOrigin(sf::Vector2f(30.f, 30.f));
        circle.setPosition(sf::Vector2f(screenWidth / 2, screenHeight / 2));
        speed = 5.f;
        this->screenWidth = screenWidth;
        this->screenHeight = screenHeight;
    }
    
    void update()
    {
        sf::Vector2f position = circle.getPosition();

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
        {
            position.y -= speed;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
        {
            position.y += speed;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
        {
            position.x -= speed;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
        {
            position.x += speed;
        }

        float radius = 30.f;
        if (position.x < radius) position.x = radius;
        if (position.x > screenWidth - radius) position.x = screenWidth - radius;
        if (position.y < radius) position.y = radius;
        if (position.y > screenHeight - radius) position.y = screenHeight - radius;

        circle.setPosition(position);
    }
    
    void draw(sf::RenderWindow& window)
    {
        window.draw(circle);
    }
    
    sf::FloatRect getBounds() const
    {
        return circle.getGlobalBounds();
    }
    
private:
    sf::CircleShape circle;
    float speed;
    float screenWidth;
    float screenHeight;
};

// 开屏动画场景
void showSplashScreen(sf::RenderWindow& window)
{
    // 加载字体（使用系统默认字体，也可以指定字体文件）
    sf::Font font;
    if (!font.openFromFile("C:\\Windows\\Fonts\\arial.ttf"))
    {
        std::cerr << "无法加载字体文件！" << std::endl;
        return;
    }
    sf::Text gameText(font, "GAME", 100);
    gameText.setFillColor(sf::Color::Green);
    gameText.setPosition(sf::Vector2f(250.f, 250.f));

    sf::Clock animationClock;
    float alpha = 0.f;
    bool fadingIn = true;

    while (window.isOpen())
    {
        // 事件处理
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        // 动画逻辑
        float elapsed = animationClock.getElapsedTime().asSeconds();

        if (fadingIn)
        {
            alpha = elapsed * 0.5f; // 2秒内渐入
            if (alpha >= 1.f)
            {
                alpha = 1.f;
                fadingIn = false;
                animationClock.restart();
            }
        }
        else
        {
            alpha = 1.f - (elapsed * 0.5f); // 2秒内渐出
            if (alpha <= 0.f)
            {
                break; // 动画结束
            }
        }

        // 更新文字透明度
        sf::Color color = gameText.getFillColor();
        color.a = static_cast<unsigned char>(alpha * 255);
        gameText.setFillColor(color);

        // 渲染
        window.clear(sf::Color::Black);
        window.draw(gameText);
        window.display();
    }
}

// 游戏场景
void gameScene(sf::RenderWindow& window)
{
    float screenWidth = window.getSize().x;
    float screenHeight = window.getSize().y;

    // 创建玩家
    Player player(screenWidth, screenHeight);

    // 敌人相关
    std::vector<Enemy> enemies;
    sf::Clock enemySpawnClock;
    const float spawnInterval = .5f; // 每0.5秒生成一个敌人
    
    // 碰撞闪烁效果
    bool isFlashing = false;
    sf::Clock flashClock;
    const float flashDuration = 0.1f; // 闪烁持续时间
    int flashCount = 0;
    const int maxFlashes = 3; // 闪烁次数

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        // 生成敌人
        if (enemySpawnClock.getElapsedTime().asSeconds() >= spawnInterval)
        {
            enemies.emplace_back(screenWidth, screenHeight);
            enemySpawnClock.restart();
        }

        // 更新玩家
        player.update();

        // 更新敌人
        for (size_t i = 0; i < enemies.size(); )
        {
            enemies[i].update();
            if (enemies[i].isOutOfBounds(screenWidth, screenHeight))
            {
                enemies.erase(enemies.begin() + i);
            }
            else
            {
                // 使用SFML内置碰撞检测
                if (player.getBounds().findIntersection(enemies[i].getBounds()).has_value())
                {
                    std::cout << "碰撞发生！" << std::endl;
                    // 这里可以添加碰撞后的逻辑，比如游戏结束、扣分等
                }
                i++;
            }
        }

        window.clear();
        
        // 绘制玩家
        player.draw(window);
        
        // 绘制敌人
        for (auto& enemy : enemies)
        {
            enemy.draw(window);
        }
        
        window.display();
    }
}

int main()
{
    // 初始化随机种子
    std::srand(std::time(nullptr));

    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "SFML Keyboard Control");
    window.setFramerateLimit(90);

    // 显示开屏动画
    showSplashScreen(window);

    // 进入游戏场景
    gameScene(window);

    return 0;
}
