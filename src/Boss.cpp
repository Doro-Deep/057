#include "Boss.h"
#include <random>

Boss::Boss(float x, float y, int level)
    : m_level(level)
    , m_health(100)
    , m_maxHealth(100)
    , m_speed(80.0f)
    , m_currentPhase(Phase::PHASE_1)
    , m_direction(1.0f, 0.0f)
    , m_moveTimer(0.0f)
    , m_moveInterval(2.0f)
    , m_shootCooldown(1.5f)
    , m_shootTimer(0.0f)
    , m_canShoot(true)
{
    setPropertiesByLevel();
    initShape();
    initHealthBar();
    setPosition(x, y);
}

Boss::~Boss()
{
}

void Boss::update(sf::Time deltaTime, const sf::Vector2f& playerPosition)
{
    float deltaSeconds = deltaTime.asSeconds();
    
    // 更新阶段
    updatePhase();
    
    if (m_currentPhase == Phase::DEFEATED)
    {
        return;
    }
    
    // 更新移动
    updateMovement(deltaTime);
    
    // 更新攻击计时器
    if (m_shootTimer > 0.0f)
    {
        m_shootTimer -= deltaSeconds;
    }
}

void Boss::draw(sf::RenderWindow& window)
{
    if (m_currentPhase == Phase::DEFEATED)
    {
        return;
    }
    
    window.draw(m_shape);
    drawHealthBar(window);
}

sf::Vector2f Boss::getPosition() const
{
    return m_shape.getPosition();
}

void Boss::setPosition(float x, float y)
{
    m_shape.setPosition(x, y);
    updateHealthBarPosition();
}

sf::FloatRect Boss::getBounds() const
{
    return m_shape.getGlobalBounds();
}

bool Boss::isDefeated() const
{
    return m_currentPhase == Phase::DEFEATED;
}

int Boss::getHealth() const
{
    return m_health;
}

int Boss::getMaxHealth() const
{
    return m_maxHealth;
}

void Boss::setHealth(int health)
{
    m_health = health;
    if (m_health < 0)
    {
        m_health = 0;
    }
}

void Boss::takeDamage(int damage)
{
    m_health -= damage;
    if (m_health < 0)
    {
        m_health = 0;
    }
}

Boss::Phase Boss::getPhase() const
{
    return m_currentPhase;
}

int Boss::getLevel() const
{
    return m_level;
}

bool Boss::canShoot() const
{
    return m_canShoot && m_shootTimer <= 0.0f;
}

void Boss::resetShootTimer()
{
    m_shootTimer = m_shootCooldown;
}

float Boss::getShootCooldown() const
{
    return m_shootCooldown;
}

std::vector<sf::Vector2f> Boss::getShootPositions() const
{
    std::vector<sf::Vector2f> positions;
    sf::Vector2f center = m_shape.getPosition();
    
    switch (m_currentPhase)
    {
        case Phase::PHASE_1:
            // 阶段1：从底部中间发射
            positions.push_back(center);
            break;
            
        case Phase::PHASE_2:
            // 阶段2：从底部左右两边发射
            positions.push_back(sf::Vector2f(center.x - 30.0f, center.y));
            positions.push_back(sf::Vector2f(center.x + 30.0f, center.y));
            break;
            
        case Phase::PHASE_3:
            // 阶段3：从底部三个位置发射
            positions.push_back(sf::Vector2f(center.x - 40.0f, center.y));
            positions.push_back(center);
            positions.push_back(sf::Vector2f(center.x + 40.0f, center.y));
            break;
            
        default:
            break;
    }
    
    return positions;
}

void Boss::setGameBounds(float left, float top, float width, float height)
{
    m_gameBounds = sf::FloatRect(left, top, width, height);
}

void Boss::initShape()
{
    // 创建一个Boss形状（大三角形）
    m_shape.setPointCount(3);
    
    // 定义三角形的三个顶点
    m_shape.setPoint(0, sf::Vector2f(0.0f, 50.0f));     // 底部
    m_shape.setPoint(1, sf::Vector2f(-60.0f, -50.0f));  // 左上角
    m_shape.setPoint(2, sf::Vector2f(60.0f, -50.0f));   // 右上角
    
    // 设置颜色
    m_shape.setFillColor(sf::Color(150, 0, 0));
    m_shape.setOutlineColor(sf::Color::White);
    m_shape.setOutlineThickness(3.0f);
    
    // 设置原点在中心
    m_shape.setOrigin(0.0f, 0.0f);
}

void Boss::initHealthBar()
{
    // 初始化血条背景
    m_healthBarBackground.setSize(sf::Vector2f(200.0f, 20.0f));
    m_healthBarBackground.setFillColor(sf::Color(50, 50, 50));
    m_healthBarBackground.setOutlineColor(sf::Color::White);
    m_healthBarBackground.setOutlineThickness(2.0f);
    
    // 初始化血条
    m_healthBar.setSize(sf::Vector2f(200.0f, 20.0f));
    m_healthBar.setFillColor(sf::Color::Red);
    
    // 设置血条位置在Boss上方
    updateHealthBarPosition();
}

void Boss::setPropertiesByLevel()
{
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution<int> dirDist(0, 1);
    
    // 根据等级设置属性
    switch (m_level)
    {
        case 1:
            m_maxHealth = 100;
            m_speed = 80.0f;
            m_shootCooldown = 2.0f;
            m_moveInterval = 3.0f;
            break;
        case 2:
            m_maxHealth = 150;
            m_speed = 100.0f;
            m_shootCooldown = 1.5f;
            m_moveInterval = 2.5f;
            break;
        case 3:
            m_maxHealth = 200;
            m_speed = 120.0f;
            m_shootCooldown = 1.2f;
            m_moveInterval = 2.0f;
            break;
        default:
            m_maxHealth = 100 + (m_level * 50);
            m_speed = 80.0f + (m_level * 10.0f);
            m_shootCooldown = 2.0f - (m_level * 0.2f);
            m_moveInterval = 3.0f - (m_level * 0.3f);
            break;
    }
    
    // 确保最小射击间隔
    if (m_shootCooldown < 0.5f)
    {
        m_shootCooldown = 0.5f;
    }
    
    // 确保最小移动间隔
    if (m_moveInterval < 1.0f)
    {
        m_moveInterval = 1.0f;
    }
    
    // 设置初始生命值
    m_health = m_maxHealth;
    
    // 设置初始方向
    m_direction = dirDist(gen) == 0 ? sf::Vector2f(-1.0f, 0.0f) : sf::Vector2f(1.0f, 0.0f);
}

void Boss::updatePhase()
{
    if (m_health <= 0)
    {
        m_currentPhase = Phase::DEFEATED;
        return;
    }
    
    // 根据生命值更新阶段
    float healthPercent = static_cast<float>(m_health) / static_cast<float>(m_maxHealth);
    
    if (healthPercent > 0.66f)
    {
        m_currentPhase = Phase::PHASE_1;
    }
    else if (healthPercent > 0.33f)
    {
        m_currentPhase = Phase::PHASE_2;
        // 阶段2：提高射击频率
        if (m_shootCooldown > 1.0f)
        {
            m_shootCooldown = 1.0f;
        }
    }
    else
    {
        m_currentPhase = Phase::PHASE_3;
        // 阶段3：进一步提高射击频率
        if (m_shootCooldown > 0.7f)
        {
            m_shootCooldown = 0.7f;
        }
    }
}

void Boss::updateMovement(sf::Time deltaTime)
{
    float deltaSeconds = deltaTime.asSeconds();
    
    // 移动计时器
    m_moveTimer += deltaSeconds;
    if (m_moveTimer >= m_moveInterval)
    {
        m_moveTimer = 0.0f;
        changeDirection();
    }
    
    // 应用移动
    m_shape.move(m_direction * m_speed * deltaSeconds);
    
    // 边界检查
    sf::FloatRect bounds = m_shape.getGlobalBounds();
    sf::Vector2f position = m_shape.getPosition();
    
    // 左边界
    if (bounds.left < m_gameBounds.left + 20.0f)
    {
        position.x = m_gameBounds.left + 20.0f + bounds.width / 2.0f;
        m_direction.x = -m_direction.x;
        m_moveTimer = 0.0f;
    }
    
    // 右边界
    if (bounds.left + bounds.width > m_gameBounds.left + m_gameBounds.width - 20.0f)
    {
        position.x = m_gameBounds.left + m_gameBounds.width - 20.0f - bounds.width / 2.0f;
        m_direction.x = -m_direction.x;
        m_moveTimer = 0.0f;
    }
    
    // 上边界（Boss只在屏幕上半部分移动）
    if (bounds.top < m_gameBounds.top + 20.0f)
    {
        position.y = m_gameBounds.top + 20.0f + bounds.height / 2.0f;
    }
    
    // 下边界
    if (bounds.top + bounds.height > m_gameBounds.top + m_gameBounds.height / 2.0f)
    {
        position.y = m_gameBounds.top + m_gameBounds.height / 2.0f - bounds.height / 2.0f;
    }
    
    m_shape.setPosition(position);
    
    // 更新血条位置
    updateHealthBarPosition();
}

void Boss::changeDirection()
{
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution<int> dirDist(0, 2);
    
    // 随机改变方向
    int choice = dirDist(gen);
    switch (choice)
    {
        case 0:
            m_direction = sf::Vector2f(-1.0f, 0.0f);
            break;
        case 1:
            m_direction = sf::Vector2f(1.0f, 0.0f);
            break;
        case 2:
            // 保持当前方向
            break;
    }
}

void Boss::drawHealthBar(sf::RenderWindow& window)
{
    // 计算血条百分比
    float healthPercent = static_cast<float>(m_health) / static_cast<float>(m_maxHealth);
    m_healthBar.setSize(sf::Vector2f(200.0f * healthPercent, 20.0f));
    
    // 根据生命值改变颜色
    if (healthPercent > 0.5f)
    {
        m_healthBar.setFillColor(sf::Color::Green);
    }
    else if (healthPercent > 0.25f)
    {
        m_healthBar.setFillColor(sf::Color::Yellow);
    }
    else
    {
        m_healthBar.setFillColor(sf::Color::Red);
    }
    
    window.draw(m_healthBarBackground);
    window.draw(m_healthBar);
}

void Boss::updateHealthBarPosition()
{
    sf::Vector2f bossPosition = m_shape.getPosition();
    sf::FloatRect bossBounds = m_shape.getGlobalBounds();
    
    // 血条在Boss上方
    float healthBarX = bossPosition.x - 100.0f;
    float healthBarY = bossBounds.top - 40.0f;
    
    m_healthBarBackground.setPosition(healthBarX, healthBarY);
    m_healthBar.setPosition(healthBarX, healthBarY);
}
