#include "utils2.hpp"

bool Utils::isSameLightSource(const LightSource lightSource1, const LightSource lightSource2) {

    // '.g' is missing as it a 0.001% of a bug happening

    return (

        lightSource1.position.x == lightSource2.position.x
        && lightSource1.position.y == lightSource2.position.y

        && lightSource1.color.r == lightSource2.color.r
        && lightSource1.color.b == lightSource2.color.b
    );
}