#ifndef COLLISION_H
#define COLLISION_H

#include <SFML/Graphics.hpp>
#include <cmath>

// 碰撞检测工具类
class Collision
{
public:
    // 圆形碰撞检测 - 最精确的圆形物体碰撞
    static bool circleCollision(const sf::Vector2f& pos1, float radius1,
                                 const sf::Vector2f& pos2, float radius2)
    {
        float dx = pos1.x - pos2.x;
        float dy = pos1.y - pos2.y;
        float distance = std::sqrt(dx * dx + dy * dy);
        return distance < (radius1 + radius2);
    }
    
    // 从矩形边界计算近似圆形半径
    static float getRadiusFromBounds(const sf::FloatRect& bounds)
    {
        // 使用矩形对角线的一半作为近似半径
        float width = bounds.width;
        float height = bounds.height;
        return std::sqrt(width * width + height * height) / 2.0f;
    }
    
    // 从矩形边界获取中心位置
    static sf::Vector2f getCenterFromBounds(const sf::FloatRect& bounds)
    {
        return sf::Vector2f(
            bounds.left + bounds.width / 2.0f,
            bounds.top + bounds.height / 2.0f
        );
    }
    
    // 混合碰撞检测：优先圆形，对于非圆形物体使用更精确的矩形
    static bool mixedCollision(const sf::FloatRect& bounds1, bool isCircular1,
                                const sf::FloatRect& bounds2, bool isCircular2)
    {
        if (isCircular1 && isCircular2)
        {
            // 两个都是圆形，使用精确的圆形碰撞
            sf::Vector2f center1 = getCenterFromBounds(bounds1);
            sf::Vector2f center2 = getCenterFromBounds(bounds2);
            float radius1 = getRadiusFromBounds(bounds1);
            float radius2 = getRadiusFromBounds(bounds2);
            return circleCollision(center1, radius1, center2, radius2);
        }
        else if (isCircular1 || isCircular2)
        {
            // 一个圆形一个矩形，使用圆形与矩形的碰撞检测
            const sf::FloatRect& circleBounds = isCircular1 ? bounds1 : bounds2;
            const sf::FloatRect& rectBounds = isCircular1 ? bounds2 : bounds1;
            
            sf::Vector2f circleCenter = getCenterFromBounds(circleBounds);
            float circleRadius = getRadiusFromBounds(circleBounds);
            
            // 找到矩形上距离圆心最近的点
            float closestX = std::max(rectBounds.left, 
                                       std::min(circleCenter.x, rectBounds.left + rectBounds.width));
            float closestY = std::max(rectBounds.top, 
                                       std::min(circleCenter.y, rectBounds.top + rectBounds.height));
            
            // 计算距离
            float dx = circleCenter.x - closestX;
            float dy = circleCenter.y - closestY;
            
            return (dx * dx + dy * dy) < (circleRadius * circleRadius);
        }
        else
        {
            // 两个都是矩形，使用带缩放因子的矩形碰撞（更宽松）
            // 缩小矩形边界，避免"擦边中"的问题
            float scaleFactor = 0.85f; // 15%的容差
            sf::FloatRect scaledBounds1(
                bounds1.left + bounds1.width * (1 - scaleFactor) / 2.0f,
                bounds1.top + bounds1.height * (1 - scaleFactor) / 2.0f,
                bounds1.width * scaleFactor,
                bounds1.height * scaleFactor
            );
            
            sf::FloatRect scaledBounds2(
                bounds2.left + bounds2.width * (1 - scaleFactor) / 2.0f,
                bounds2.top + bounds2.height * (1 - scaleFactor) / 2.0f,
                bounds2.width * scaleFactor,
                bounds2.height * scaleFactor
            );
            
            return scaledBounds1.intersects(scaledBounds2);
        }
    }
};

// 可碰撞物体的接口
class ICollidable
{
public:
    virtual ~ICollidable() = default;
    
    // 获取碰撞边界
    virtual sf::FloatRect getCollisionBounds() const = 0;
    
    // 是否是圆形物体（影响碰撞检测算法选择）
    virtual bool isCircular() const = 0;
    
    // 获取碰撞半径（如果是圆形）
    virtual float getCollisionRadius() const
    {
        return Collision::getRadiusFromBounds(getCollisionBounds());
    }
    
    // 获取碰撞中心
    virtual sf::Vector2f getCollisionCenter() const
    {
        return Collision::getCenterFromBounds(getCollisionBounds());
    }
};

#endif // COLLISION_H
