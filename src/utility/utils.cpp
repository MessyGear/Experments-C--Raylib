#include "Utils.hpp"

Input getInput() {

    return {

        (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)),
        (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)),
        (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_SPACE))
    };
}



#if DEBUG_ENABLED

float Utils::xdebugingvalue = 3.5f;
float Utils::ydebugingvalue = 3.5f;

void Utils::TheDebugFunc() {

    if(!IsKeyDown(KEY_LEFT_SHIFT)) {

        if(IsKeyPressed(KEY_O)) {

            xdebugingvalue += 0.02;
            Terminal::log("X: " + Utils::toString(xdebugingvalue));
        } else if(IsKeyPressed(KEY_L)) {

            xdebugingvalue -= 0.02;
            Terminal::log("X: " + Utils::toString(xdebugingvalue));
        } else if(IsKeyPressed(KEY_K)) {

            ydebugingvalue += 0.02;
            Terminal::log("Y: " + Utils::toString(ydebugingvalue));
        } else if(IsKeyPressed(KEY_J)) {

            ydebugingvalue -= 0.02;
            Terminal::log("Y: " + Utils::toString(ydebugingvalue));
        }
    } else {

        
        if(IsKeyDown(KEY_O)) {

            xdebugingvalue += 0.5;
            Terminal::log("X: " + Utils::toString(xdebugingvalue));
        } else if(IsKeyDown(KEY_L)) {

            xdebugingvalue -= 0.5;
            Terminal::log("X: " + Utils::toString(xdebugingvalue));
        } else if(IsKeyDown(KEY_K)) {

            ydebugingvalue += 0.5;
            Terminal::log("Y: " + Utils::toString(ydebugingvalue));
        } else if(IsKeyDown(KEY_J)) {

            ydebugingvalue -= 0.5;
            Terminal::log("Y: " + Utils::toString(ydebugingvalue));
        }
    }
}

#endif

// Try to not use asserts that often

void Utils::exitApp(const std::string errorInfo) {

    CloseWindow();
    std::cerr << "\033[31m" << errorInfo << "\033[37m" << '\n';

    std::ofstream file("errors.log");

    file << errorInfo;

    file.close();

#if DEBUG_ENABLED

    __debugbreak;

    std::cout << "Press ENTER to exit the Application as a Error has occured [PLAYER]: ";
    std::cin.get();

    exit(EXIT_FAILURE);
#endif
}
Vector2 Utils::convertToGLCoords(const Vector2 object) {

    return {
        object.x * (1.0f / getScreenSizeV().x), 
        1.0f - object.y * (1.0f / getScreenSizeV().y)
    }; 
}

Rectangle Utils::convertToGLRect(const Rectangle object) {

    return {
        object.x * (1.0f / getScreenSizeV().x), 
        1.0f - (object.y + object.height) * (1.0f / getScreenSizeV().y),
        object.width * (1.0f / getScreenSizeV().x),
        object.height * (1.0f / getScreenSizeV().y),
    };
}

bool Utils::isSameXY(const Rectangle aObject, const Rectangle bObject) {

    return (
        aObject.x == bObject.x &&
        aObject.y == bObject.y
    );
}

bool Utils::isSameXY(const Vector2 aObject, const Vector2 bObject) {

    return (
        aObject.x == bObject.x &&
        aObject.y == bObject.y
    );
}

// what the fish?

bool Utils::isSameXY(const Vector2 aObject, const Vector2 bObject, const Vector2 bObject2) {

    return (
        (
            aObject.x == bObject.x &&
            aObject.y == bObject.y
        ) 
        ||
        (
            aObject.x == bObject2.x &&
            aObject.y == bObject2.y
        )
    );
}

bool Utils::isSameXorY(const Vector2 aObject, const Vector2 bObject) {

    return (
        aObject.x == bObject.x ||
        aObject.y == bObject.y
    );
}

// These funcs are not used LOL, don't use them, I burrowed code thinking I will use these.

void Utils::collisionActionX(Rectangle &aObject, const Rectangle ahitBox, const Rectangle bHitBox, Vector2 &aVelocity, bool resetVelocity) {

    // Double-check Collision #BUG-FIX

    if(!CheckCollisionRecs(ahitBox, bHitBox)) 
        return;
            
#if DEBUG_ENABLED

    DrawText("COLLISON X!!!", 400, 400, 30, RED);

#endif
    if(aVelocity.x > 0) {
                
        const float offset = ahitBox.x - aObject.x + ahitBox.width + 0.01;

        aObject.x = bHitBox.x - offset;
    }
        
    if(aVelocity.x < 0) {
                
        const float offset = ahitBox.x - aObject.x - 0.01;

        aObject.x = bHitBox.x + bHitBox.width - offset;
    }

    if(resetVelocity) aVelocity.x = 0;
}

void Utils::collisionActionY(Rectangle &aObject, const Rectangle ahitBox, const Rectangle bHitBox, Vector2 &aVelocity, bool resetVelocity) {

    // Double-check Collision #BUG-FIX

    if(!CheckCollisionRecs(ahitBox, bHitBox)) 
        return;

#if DEBUG_ENABLED

    DrawText("COLLISON Y!!!", 400, 400, 30, RED);

#endif

    if(aVelocity.y > 0) {
                
        const float offset = ahitBox.y - aObject.y + ahitBox.height;

        aObject.y = bHitBox.y - offset;
    }
        
    if(aVelocity.y < 0) {
                
        const float offset = ahitBox.y - aObject.y;

        aObject.y = bHitBox.y + bHitBox.height - offset;
    }

    if(resetVelocity) aVelocity.y = 0;
}

std::string Utils::toString(int num) {

    // This exists due to stuipid people around the world.

#if defined(__GNUC__) || defined(__GNUG__) || defined(__clang__)

    return std::to_string(num);

#else

    // VS C++ compiler
    return to_string(num);
#endif

}

Rectangle Utils::getScreenRect() {

    return {0, 0, (float) GetScreenWidth(), (float) GetScreenHeight()};
}

Vector2 Utils::getScreenSizeV() {

    return {(float) GetScreenWidth(), (float) GetScreenHeight()};
}

Vector2 Utils::getMousePosForOpenGL() {

    // Since OpenGL is stuipid, we need to flip Y-axis

    return {GetMousePosition().x, GetScreenHeight() - GetMousePosition().y};
}

void Utils::debugRect(Rectangle object) {

    DrawRectangleRec(object, {255, 0, 0, 100});
}

bool Mouse::isHovering(const Rectangle object) {

    return CheckCollisionPointRec(GetMousePosition(), object);
}

bool Mouse::isClickedL(const Rectangle object) {

    return (CheckCollisionPointRec(GetMousePosition(), object) && IsMouseButtonDown(MOUSE_BUTTON_LEFT));
}

bool Mouse::isClickedR(const Rectangle object) {

    return (CheckCollisionPointRec(GetMousePosition(), object) && IsMouseButtonDown(MOUSE_BUTTON_RIGHT));
}

bool Mouse::isClickedOnceL(const Rectangle object) {


    return (CheckCollisionPointRec(GetMousePosition(), object) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT));
}

bool Mouse::isClickedLforCircle(const Vector2 position, const float radius) {

    return (
        CheckCollisionPointCircle(GetMousePosition(), position, radius) 
        && IsMouseButtonDown(MOUSE_BUTTON_LEFT)
    );
}

bool Mouse::isClickedOnceR(const Rectangle object) {


    return (CheckCollisionPointRec(GetMousePosition(), object) && IsMouseButtonPressed(MOUSE_BUTTON_RIGHT));
}

std::string Utils::formatZeros(int num, int width) {

    // This func can fail when overflow happens, don't know if it works in release?

    std::string numText;
    int leadingZero;

    try {

        numText = Utils::toString(num);
        leadingZero = width - numText.length();
    } catch(const std::exception& e) {

#if DEBUG_ENABLED

        std::cerr << e.what() << '\n';
#endif

        Utils::exitApp(
            "Overflow Money, The variable `NumText` value (Integar): " + numText + " To fix simply go to"
            " the Data/Money.txt and edit this to become a number below 4 digits"
        );
    }
    
    if(num >= 0)
        numText = 'x' + std::string(leadingZero, '0') + numText;
    else numText = "x" + numText;

    return numText;
}

void Terminal::log(std::string data, LogType logtype) {

#if DEBUG_ENABLED

    switch(logtype) {

        case APP_ERROR:
            std::cout << "\033[91m" << data << "\033[37m \n";

        case WARNING:
            std::cout << "\033[93m" << data << "\033[37m \n";

        case INFO:
            std::cout << "\033[92m" << data << "\033[37m \n";
    }
#endif

}

void Terminal::clear() {

#if _WIN32

    system("cls");
#else

    system("clear");
#endif
}
