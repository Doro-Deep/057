#include "Bullet.h"

Bullet::Bullet(float x, float y, Type type)
    : m_type(type)
    , m_speed(500.0f)
    , m_damage(1)
    , m_direction(0.0f, -1.0f)
    , m_topBound(0.0f)
    , m_bottomBound(0.0f)
{
    setPropertiesByType();
    initShape();
    m_shape.setPosition(x, y);
}

Bullet::~Bullet()
{
}

void Bullet::update(sf::Time deltaTime)
{
    float deltaSeconds = deltaTime.asSeconds();
    m_shape.move(m_direction * m_speed * deltaSeconds);
}

void Bullet::draw(sf::RenderWindow& window)
{
    window.draw(m_shape);
}

sf::Vector2f Bullet::getPosition() const
{
    return m_shape.getPosition();
}

sf::FloatRect Bullet::getBounds() const
{
    return m_shape.getGlobalBounds();
}

bool Bullet::isOffScreen() const
{
    sf::FloatRect bounds = m_shape.getGlobalBounds();
    
    // 向上移动的子弹
    if (m_direction.y < 0)
    {
        return bounds.top + bounds.height < m_topBound;
    }
    // 向下移动的子弹
    else
    {
        return bounds.top > m_bottomBound;
    }
}

int Bullet::getDamage() const
{
    return m_damage;
}

void Bullet::setDamage(int damage)
{
    m_damage = damage;
}

Bullet::Type Bullet::getType() const
{
    return m_type;
}

void Bullet::setGameBounds(float top, float bottom)
{
    m_topBound = top;
    m_bottomBound = bottom;
}

void Bullet::initShape()
{
    // 根据类型设置不同的形状
    switch (m_type)
    {
        case Type::NORMAL:
            m_shape.setSize(sf::Vector2f(6.0f, 20.0f));
            m_shape.setFillColor(sf::Color::Yellow);
            m_shape.setOrigin(3.0f, 10.0f);
            break;
            
        case Type::DOUBLE:
            m_shape.setSize(sf::Vector2f(8.0f, 22.0f));
            m_shape.setFillColor(sf::Color(255, 200, 0));
            m_shape.setOrigin(4.0f, 11.0f);
            break;
            
        case Type::TRIPLE:
            m_shape.setSize(sf::Vector2f(10.0f, 25.0f));
            m_shape.setFillColor(sf::Color(255, 150, 0));
            m_shape.setOrigin(5.0f, 12.5f);
            break;
            
        case Type::LASER:
            m_shape.setSize(sf::Vector2f(8.0f, 30.0f));
            m_shape.setFillColor(sf::Color::Cyan);
            m_shape.setOutlineColor(sf::Color::White);
            m_shape.setOutlineThickness(1.0f);
            m_shape.setOrigin(4.0f, 15.0f);
            break;
    }
}

void Bullet::setPropertiesByType()
{
    switch (m_type)
    {
        case Type::NORMAL:
            m_speed = 500.0f;
            m_damage = 1;
            break;
        case Type::DOUBLE:
            m_speed = 550.0f;
            m_damage = 1;
            break;
        case Type::TRIPLE:
            m_speed = 600.0f;
            m_damage = 1;
            break;
        case Type::LASER:
            m_speed = 800.0f;
            m_damage = 2;
            break;
    }
}
