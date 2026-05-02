#include "LevelConfig.h"
#include <random>
#include <stdexcept>

LevelConfig::LevelConfig()
{
    loadDefaultLevels();
}

void LevelConfig::loadDefaultLevels()
{
    // 清空现有关卡
    m_levels.clear();
    
    // ========== 第1关 ==========
    LevelData level1;
    level1.levelNumber = 1;
    level1.levelName = "First Contact";
    level1.enemiesToBoss = 20;
    level1.enemySpawnInterval = 1.5f;
    level1.powerUpSpawnInterval = 8.0f;
    level1.bossMultiplier = 1.0f;
    level1.bossHealth = 100;
    level1.bossSpeed = 80.0f;
    level1.bossShootCooldown = 1.5f;
    
    // 第1关敌人权重：简单敌人
    level1.enemyWeights = {
        {ASTEROID_SMALL, 40},    // 小陨石 - 最常见
        {DRONE, 35},              // 普通无人机
        {SCOUT, 25}               // 快速侦察机 - 新增
    };
    m_levels[1] = level1;
    
    // ========== 第2关 ==========
    LevelData level2;
    level2.levelNumber = 2;
    level2.levelName = "Asteroid Belt";
    level2.enemiesToBoss = 30;
    level2.enemySpawnInterval = 1.3f;
    level2.powerUpSpawnInterval = 7.5f;
    level2.bossMultiplier = 1.3f;
    level2.bossHealth = 130;
    level2.bossSpeed = 90.0f;
    level2.bossShootCooldown = 1.3f;
    
    // 第2关敌人权重：中等难度
    level2.enemyWeights = {
        {ASTEROID_MEDIUM, 30},    // 中型陨石
        {ADVANCED_DRONE, 25},     // 高级无人机
        {HEAVY, 25},              // 重型装甲机 - 新增
        {SUICIDE, 20}             // 自爆机 - 新增
    };
    m_levels[2] = level2;
    
    // ========== 第3关 ==========
    LevelData level3;
    level3.levelNumber = 3;
    level3.levelName = "Deep Space";
    level3.enemiesToBoss = 40;
    level3.enemySpawnInterval = 1.1f;
    level3.powerUpSpawnInterval = 7.0f;
    level3.bossMultiplier = 1.6f;
    level3.bossHealth = 160;
    level3.bossSpeed = 100.0f;
    level3.bossShootCooldown = 1.1f;
    
    // 第3关敌人权重：混合所有类型
    level3.enemyWeights = {
        {ASTEROID_SMALL, 15},
        {ASTEROID_MEDIUM, 15},
        {ASTEROID_LARGE, 10},
        {DRONE, 10},
        {ADVANCED_DRONE, 15},
        {SCOUT, 10},
        {HEAVY, 15},
        {SUICIDE, 10}
    };
    m_levels[3] = level3;
    
    // ========== 第4关（可选扩展）==========
    LevelData level4;
    level4.levelNumber = 4;
    level4.levelName = "Enemy Territory";
    level4.enemiesToBoss = 50;
    level4.enemySpawnInterval = 0.9f;
    level4.powerUpSpawnInterval = 6.5f;
    level4.bossMultiplier = 2.0f;
    level4.bossHealth = 200;
    level4.bossSpeed = 110.0f;
    level4.bossShootCooldown = 0.9f;
    
    // 第4关敌人权重：高难度敌人为主
    level4.enemyWeights = {
        {ASTEROID_LARGE, 20},
        {ADVANCED_DRONE, 20},
        {SCOUT, 15},
        {HEAVY, 25},
        {SUICIDE, 20}
    };
    m_levels[4] = level4;
    
    // ========== 第5关（可选扩展）==========
    LevelData level5;
    level5.levelNumber = 5;
    level5.levelName = "Final Stand";
    level5.enemiesToBoss = 60;
    level5.enemySpawnInterval = 0.7f;
    level5.powerUpSpawnInterval = 6.0f;
    level5.bossMultiplier = 2.5f;
    level5.bossHealth = 250;
    level5.bossSpeed = 120.0f;
    level5.bossShootCooldown = 0.7f;
    
    // 第5关敌人权重：所有高难度敌人
    level5.enemyWeights = {
        {ADVANCED_DRONE, 20},
        {SCOUT, 20},
        {HEAVY, 30},
        {SUICIDE, 30}
    };
    m_levels[5] = level5;
    
    // 设置默认关卡（当关卡数超过配置时使用）
    m_defaultLevel = level5;
    m_defaultLevel.levelNumber = 6;
    m_defaultLevel.levelName = "Infinite Challenge";
    m_defaultLevel.enemiesToBoss = 70;
}

const LevelData& LevelConfig::getLevel(int levelNumber) const
{
    auto it = m_levels.find(levelNumber);
    if (it != m_levels.end())
    {
        return it->second;
    }
    
    // 如果找不到指定关卡，返回默认关卡但调整难度
    // 对于超过配置的关卡，难度递增
    static LevelData dynamicLevel;
    dynamicLevel = m_defaultLevel;
    
    int extraLevels = levelNumber - static_cast<int>(m_levels.size());
    float difficultyMultiplier = 1.0f + (extraLevels * 0.1f);
    
    dynamicLevel.levelNumber = levelNumber;
    dynamicLevel.levelName = "Level " + std::to_string(levelNumber);
    dynamicLevel.enemiesToBoss = m_defaultLevel.enemiesToBoss + (extraLevels * 10);
    dynamicLevel.enemySpawnInterval = std::max(0.5f, m_defaultLevel.enemySpawnInterval - (extraLevels * 0.05f));
    dynamicLevel.bossMultiplier = m_defaultLevel.bossMultiplier * difficultyMultiplier;
    dynamicLevel.bossHealth = static_cast<int>(m_defaultLevel.bossHealth * difficultyMultiplier);
    
    return dynamicLevel;
}

int LevelConfig::calculateTotalWeight(const std::vector<EnemyWeight>& weights) const
{
    int total = 0;
    for (const auto& w : weights)
    {
        total += w.weight;
    }
    return total;
}

int LevelConfig::selectEnemyType(int levelNumber) const
{
    const LevelData& level = getLevel(levelNumber);
    
    if (level.enemyWeights.empty())
    {
        return ASTEROID_SMALL; // 默认返回小陨石
    }
    
    int totalWeight = calculateTotalWeight(level.enemyWeights);
    
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(0, totalWeight - 1);
    
    int random = dist(gen);
    int cumulative = 0;
    
    for (const auto& weight : level.enemyWeights)
    {
        cumulative += weight.weight;
        if (random < cumulative)
        {
            return weight.type;
        }
    }
    
    // 兜底
    return level.enemyWeights.back().type;
}

void LevelConfig::addLevel(const LevelData& levelData)
{
    m_levels[levelData.levelNumber] = levelData;
}
