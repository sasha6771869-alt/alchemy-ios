#include "alchemyengine.h"
#include <QRandomGenerator>

AlchemyEngine::AlchemyEngine(QObject *parent)
    : QObject(parent)
{
    m_recipeGraph[{"water", "moon_fern"}] = "night_base";
    m_recipeGraph[{"night_base", "owl_eye"}] = "night_vision";
    m_recipeGraph[{"water", "fire_root"}] = "energy_base";
    m_recipeGraph[{"energy_base", "crystal_dust"}] = "speed_potion";
    m_recipeGraph[{"night_vision", "mint_leaf"}] = "pure_night_vision";

    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &AlchemyEngine::onTimerTick);
    m_timer->start(500);

    generateNewOrder();
}

void AlchemyEngine::addIngredient(const QString &ingredientId)
{
    if (m_addedIngredients.size() >= 4) {
        m_statusMessage = "Котел переполнен! Слейте или подайте зелье.";
        emit statusChanged();
        return;
    }

    m_addedIngredients.append(ingredientId);

    if (ingredientId == "moon_fern") {
        m_toxicity += 15;
    } else if (ingredientId == "owl_eye") {
        m_toxicity += 25;
    } else if (ingredientId == "fire_root") {
        m_temperature += 20;
        m_toxicity += 10;
    } else if (ingredientId == "crystal_dust") {
        m_toxicity += 15;
    } else if (ingredientId == "mint_leaf") {
        m_toxicity = qMax(0, m_toxicity - 25);
        m_temperature = qMax(20, m_temperature - 15);
    }

    evaluateRecipeGraph();
    emit cauldronChanged();
}

void AlchemyEngine::evaluateRecipeGraph()
{
    QPair<QString, QString> transition = {m_currentPotionId, m_addedIngredients.last()};

    if (m_recipeGraph.contains(transition)) {
        m_currentPotionId = m_recipeGraph[transition];
    } else if (m_addedIngredients.last() != "mint_leaf") {
        m_currentPotionId = "sludge";
        m_toxicity += 30;
    }

    if (m_currentPotionId == "night_base") {
        m_potionStateName = "Лунный настой";
        m_liquidColor = QColor("#5dade2");
    } else if (m_currentPotionId == "night_vision" || m_currentPotionId == "pure_night_vision") {
        m_potionStateName = "Зелье ночного зрения";
        m_liquidColor = QColor("#8e44ad");
    } else if (m_currentPotionId == "energy_base") {
        m_potionStateName = "Огненный отвар";
        m_liquidColor = QColor("#e67e22");
    } else if (m_currentPotionId == "speed_potion") {
        m_potionStateName = "Зелье скорости";
        m_liquidColor = QColor("#f1c40f");
    } else if (m_currentPotionId == "sludge") {
        m_potionStateName = "Нестабильная жижа";
        m_liquidColor = QColor("#556b2f");
    }

    m_statusMessage = "Добавлен компонент. Следите за температурой!";
    emit statusChanged();
}

void AlchemyEngine::toggleHeat()
{
    m_isHeating = !m_isHeating;
    m_statusMessage = m_isHeating ? "Горелка включена! Температура растет." : "Горелка выключена.";
    emit statusChanged();
}

void AlchemyEngine::onTimerTick()
{
    if (m_isHeating) {
        m_temperature += 5;
        if (m_temperature >= 70 && m_currentPotionId != "water") {
            m_brewProgress += 10;
        }
        if (m_temperature > 130) {
            m_statusMessage = "БАБАХ! Котел перегрелся! Начните заново.";
            emit statusChanged();
            clearCauldron();
            return;
        }
    } else {
        if (m_temperature > 25) {
            m_temperature -= 2;
        }
    }
    emit cauldronChanged();
}

void AlchemyEngine::servePotion()
{
    if (m_brewProgress < 80) {
        m_statusMessage = "Зелье еще сырое! Прогрейте его (готовность >= 80%).";
        emit statusChanged();
        return;
    }
    if (m_brewProgress > 120) {
        m_statusMessage = "Вы переварили зелье! Клиент отказался платить.";
        emit statusChanged();
        clearCauldron();
        return;
    }

    bool rightType = (m_currentPotionId == m_targetPotionId) ||
                     (m_targetPotionId == "night_vision" && m_currentPotionId == "pure_night_vision");

    if (rightType && m_toxicity <= m_maxAllowedToxicity) {
        m_score += 100;
        m_statusMessage = "Идеально! Клиент доволен (+100 очков).";
        emit scoreChanged();
        clearCauldron();
        generateNewOrder();
    } else if (!rightType) {
        m_statusMessage = "Не тот рецепт! Клиент заказывал другое зелье.";
    } else {
        m_statusMessage = "Слишком токсично! Добавьте лист мяты для очистки.";
    }
    emit statusChanged();
}

void AlchemyEngine::clearCauldron()
{
    m_isHeating = false;
    m_addedIngredients.clear();
    m_currentPotionId = "water";
    m_potionStateName = "Чистая вода";
    m_liquidColor = QColor("#3498db");
    m_temperature = 25;
    m_toxicity = 0;
    m_brewProgress = 0;
    emit cauldronChanged();
}

void AlchemyEngine::generateNewOrder()
{
    int r = QRandomGenerator::global()->bounded(2);
    if (r == 0) {
        m_targetPotionId = "night_vision";
        m_maxAllowedToxicity = 20;
        m_currentOrderText = "Заказ: «Зелье ночного зрения»\nУсловие: Токсичность не выше 20% (используй Мяту!)";
    } else {
        m_targetPotionId = "speed_potion";
        m_maxAllowedToxicity = 30;
        m_currentOrderText = "Заказ: «Зелье скорости»\nУсловие: Токсичность не выше 30%";
    }
    emit orderChanged();
}
