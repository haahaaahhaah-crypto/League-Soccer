#include "touchgamepad.hpp"

#include <algorithm>
#include <cmath>

HIDTouchGamepad::HIDTouchGamepad()
    : stickActive(false),
      stickFingerId(0),
      stickOriginX(0.0f),
      stickOriginY(0.0f),
      stickCurrentX(0.0f),
      stickCurrentY(0.0f) {
  deviceType = e_HIDeviceType_Gamepad;
  for (int i = 0; i < e_ButtonFunction_Size; ++i) {
    buttonState[i] = false;
    prevButtonState[i] = false;
  }
}

HIDTouchGamepad::TouchButtonZone HIDTouchGamepad::MapZone(float x, float y) const {
  if (x >= 0.40f && x <= 0.60f && y < 0.20f) {
    return {e_ButtonFunction_Start, e_ButtonFunction_Select};
  }
  if (x >= 0.75f && y > 0.70f) {
    return {e_ButtonFunction_ShortPass, e_ButtonFunction_Pressure};
  }
  if (x >= 0.75f && y >= 0.45f && y <= 0.70f) {
    return {e_ButtonFunction_Shot, e_ButtonFunction_Sliding};
  }
  if (x >= 0.55f && x < 0.75f && y > 0.70f) {
    return {e_ButtonFunction_LongPass, e_ButtonFunction_Switch};
  }
  if (x >= 0.75f && y < 0.45f) {
    return {e_ButtonFunction_Sprint, e_ButtonFunction_Sprint};
  }
  return {e_ButtonFunction_HighPass, e_ButtonFunction_TeamPressure};
}

void HIDTouchGamepad::HandleTouchEvent(const SDL_Event& event) {
  std::lock_guard<std::mutex> lock(stateMutex);

  const SDL_FingerID fid = event.tfinger.fingerId;
  const float x = event.tfinger.x;
  const float y = event.tfinger.y;

  if (event.type == SDL_FINGERDOWN) {
    if (x < 0.5f && !stickActive) {
      stickActive = true;
      stickFingerId = fid;
      stickOriginX = x;
      stickOriginY = y;
      stickCurrentX = x;
      stickCurrentY = y;
    } else if (x >= 0.5f || (x >= 0.40f && x <= 0.60f && y < 0.20f)) {
      TouchButtonZone zone = MapZone(x, y);
      activeButtonFingers[fid] = zone;
      buttonState[zone.primary] = true;
      buttonState[zone.secondary] = true;
    }
  } else if (event.type == SDL_FINGERMOTION) {
    if (stickActive && fid == stickFingerId) {
      stickCurrentX = x;
      stickCurrentY = y;
    }
  } else if (event.type == SDL_FINGERUP) {
    if (stickActive && fid == stickFingerId) {
      stickActive = false;
      stickCurrentX = stickOriginX;
      stickCurrentY = stickOriginY;
    }
    auto it = activeButtonFingers.find(fid);
    if (it != activeButtonFingers.end()) {
      buttonState[it->second.primary] = false;
      buttonState[it->second.secondary] = false;
      activeButtonFingers.erase(it);
    }
  }
}

void HIDTouchGamepad::Process() {
  std::lock_guard<std::mutex> lock(stateMutex);

  for (int i = 0; i < e_ButtonFunction_Size; ++i) {
    prevButtonState[i] = buttonState[i];
  }

  if (stickActive) {
    const float radius = 0.12f;
    float dx = (stickCurrentX - stickOriginX) / radius;
    float dy = (stickCurrentY - stickOriginY) / radius;
    float len = std::sqrt(dx * dx + dy * dy);
    if (len > 1.0f) {
      dx /= len;
      dy /= len;
    }
    if (len < 0.12f) {
      dx = 0.0f;
      dy = 0.0f;
    }
    direction = Vector3(dx, -dy, 0.0f);
    buttonState[e_ButtonFunction_Left] = dx < -0.5f;
    buttonState[e_ButtonFunction_Right] = dx > 0.5f;
    buttonState[e_ButtonFunction_Up] = dy < -0.5f;
    buttonState[e_ButtonFunction_Down] = dy > 0.5f;
  } else {
    direction = Vector3(0.0f, 0.0f, 0.0f);
    buttonState[e_ButtonFunction_Left] = false;
    buttonState[e_ButtonFunction_Right] = false;
    buttonState[e_ButtonFunction_Up] = false;
    buttonState[e_ButtonFunction_Down] = false;
  }
}

bool HIDTouchGamepad::GetButton(e_ButtonFunction buttonFunction) {
  std::lock_guard<std::mutex> lock(stateMutex);
  return buttonState[buttonFunction];
}

float HIDTouchGamepad::GetButtonValue(e_ButtonFunction buttonFunction) {
  std::lock_guard<std::mutex> lock(stateMutex);
  return buttonState[buttonFunction] ? 1.0f : 0.0f;
}

void HIDTouchGamepad::SetButton(e_ButtonFunction buttonFunction, bool state) {
  std::lock_guard<std::mutex> lock(stateMutex);
  buttonState[buttonFunction] = state;
}

bool HIDTouchGamepad::GetPreviousButtonState(e_ButtonFunction buttonFunction) {
  std::lock_guard<std::mutex> lock(stateMutex);
  return prevButtonState[buttonFunction];
}

Vector3 HIDTouchGamepad::GetDirection() {
  std::lock_guard<std::mutex> lock(stateMutex);
  return direction;
}
