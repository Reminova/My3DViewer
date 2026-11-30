#pragma once

#include <functional>
#include <string>

struct GLFWwindow;

// Модифікатори клавіш (бітові прапорці, значення збігаються з GLFW_MOD_*)
enum class Modifier : int
{
    None     = 0,
    Shift    = 0x0001,
    Control  = 0x0002,
    Alt      = 0x0004,
    Super    = 0x0008,
    CapsLock = 0x0010,
    NumLock  = 0x0020
};

inline Modifier operator|(Modifier a, Modifier b) { return static_cast<Modifier>(static_cast<int>(a) | static_cast<int>(b)); }
inline Modifier operator&(Modifier a, Modifier b) { return static_cast<Modifier>(static_cast<int>(a) & static_cast<int>(b)); }
inline bool hasModifier(Modifier mods, Modifier m) { return (static_cast<int>(mods) & static_cast<int>(m)) != 0; }

// Дії з клавішею або кнопкою миші
enum class Action : int
{
    Release = 0,
    Press   = 1,
    Repeat  = 2
};

// Кнопки миші
enum class ButtonCode : int
{
    Button_0 = 0, Button_1, Button_2, Button_3,
    Button_4, Button_5, Button_6, Button_7,
    Left   = Button_0,
    Right  = Button_1,
    Middle = Button_2
};

// Коди клавіш (значення збігаються з GLFW_KEY_*)
enum class KeyCode : int
{
    Unknown = -1,
    Space = 32,
    Apostrophe = 39,
    Comma = 44,
    Minus = 45,
    Period = 46,
    Slash = 47,
    Num0 = 48,
    Num1 = 49,
    Num2 = 50,
    Num3 = 51,
    Num4 = 52,
    Num5 = 53,
    Num6 = 54,
    Num7 = 55,
    Num8 = 56,
    Num9 = 57,
    Semicolon = 59,
    Equal = 61,
    A = 65,
    B = 66,
    C = 67,
    D = 68,
    E = 69,
    F = 70,
    G = 71,
    H = 72,
    I = 73,
    J = 74,
    K = 75,
    L = 76,
    M = 77,
    N = 78,
    O = 79,
    P = 80,
    Q = 81,
    R = 82,
    S = 83,
    T = 84,
    U = 85,
    V = 86,
    W = 87,
    X = 88,
    Y = 89,
    Z = 90,
    LeftBracket = 91,
    Backslash = 92,
    RightBracket = 93,
    GraveAccent = 96,
    Escape = 256,
    Enter = 257,
    Tab = 258,
    Backspace = 259,
    Insert = 260,
    Delete = 261,
    Right = 262,
    Left = 263,
    Down = 264,
    Up = 265,
    PageUp = 266,
    PageDown = 267,
    Home = 268,
    End = 269,
    CapsLock = 280,
    ScrollLock = 281,
    NumLock = 282,
    PrintScreen = 283,
    Pause = 284,
    F1 = 290,
    F2 = 291,
    F3 = 292,
    F4 = 293,
    F5 = 294,
    F6 = 295,
    F7 = 296,
    F8 = 297,
    F9 = 298,
    F10 = 299,
    F11 = 300,
    F12 = 301,
    Kp0 = 320,
    Kp1 = 321,
    Kp2 = 322,
    Kp3 = 323,
    Kp4 = 324,
    Kp5 = 325,
    Kp6 = 326,
    Kp7 = 327,
    Kp8 = 328,
    Kp9 = 329,
    KpDecimal = 330,
    KpDivide = 331,
    KpMultiply = 332,
    KpSubtract = 333,
    KpAdd = 334,
    KpEnter = 335,
    KpEqual = 336,
    LeftShift = 340,
    LeftControl = 341,
    LeftAlt = 342,
    LeftSuper = 343,
    RightShift = 344,
    RightControl = 345,
    RightAlt = 346,
    RightSuper = 347,
    Menu = 348,
};

class ViewerWindow
{
public:
    using KeyCallback         = std::function<void(KeyCode, Action, Modifier)>;
    using MouseButtonCallback = std::function<void(ButtonCode, Action, Modifier)>;
    using CursorCallback      = std::function<void(double, double)>;
    using ScrollCallback      = std::function<void(double, double)>;

    ViewerWindow(const std::string& title, int width, int height);
    ~ViewerWindow();

    ViewerWindow(const ViewerWindow&) = delete;
    ViewerWindow& operator=(const ViewerWindow&) = delete;

    void setKeyCallback(KeyCallback callback)               { m_keyCallback = std::move(callback); }
    void setMouseButtonCallback(MouseButtonCallback callback) { m_mouseButtonCallback = std::move(callback); }
    void setCursorCallback(CursorCallback callback)         { m_cursorCallback = std::move(callback); }
    void setScrollCallback(ScrollCallback callback)         { m_scrollCallback = std::move(callback); }

    // Розміри області малювання (framebuffer) у пікселях
    int getWidth() const;
    int getHeight() const;

    GLFWwindow* getGLFWHandle() const { return m_ptrHandle; }

private:
    friend void keyCallback(GLFWwindow*, int, int, int, int);
    friend void mouseButtonCallback(GLFWwindow*, int, int, int);
    friend void cursorCallback(GLFWwindow*, double, double);
    friend void scrollCallback(GLFWwindow*, double, double);

    GLFWwindow* m_ptrHandle = nullptr;

    KeyCallback         m_keyCallback;
    MouseButtonCallback m_mouseButtonCallback;
    CursorCallback      m_cursorCallback;
    ScrollCallback      m_scrollCallback;
};
