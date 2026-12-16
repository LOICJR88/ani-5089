#pragma once

#include <cmath>

inline float VitesseSeuillee(float manche, float zone, float vitesseMax) {
    const float absolue = std::fabs(manche);
    if (absolue < zone) {
        return 0.0f;
    }
    const float vitesse = vitesseMax * absolue;
    return (manche < 0.0f) ? -vitesse : vitesse;
}

inline float VitesseRetiree(float manche, float zone, float vitesseMax) {
    const float absolue = std::fabs(manche);
    if (absolue < zone) {
        return 0.0f;
    }
    float vitesse = vitesseMax;
    if (zone < 1.0f) {
        vitesse = vitesseMax * (absolue - zone) / (1.0f - zone);
    }
    return (manche < 0.0f) ? -vitesse : vitesse;
}