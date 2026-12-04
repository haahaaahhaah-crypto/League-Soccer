#ifndef _HPP_TOUCHGAMEPAD
#define _HPP_TOUCHGAMEPAD

#include <SDL2/SDL.h>

#include <map>
#include <mutex>

#include "ihidevice.hpp"

class HIDTouchGamepad : public IHIDevice {
public:
  HIDTouchGamepad();
  virtual ~HIDTouchGamepad() {}

  virtual void LoadConfig() override {}
  virtual void SaveConfig() override {}

  virtual void Process() override;

  virtual bool GetButton(e_ButtonFunction buttonFunction) override;
  virtual float GetButtonValue(e_ButtonFunction buttonFunction) override;
  virtual void SetButton(e_ButtonFunction buttonFunction, bool state) override;
  virtual bool GetPreviousButtonState(e_ButtonFunction buttonFunction) override;
  virtual Vector3 GetDirection() override;

  virtual void SetRumble(float low_frequency, float high_frequency, unsigned int duration_ms) override {}

  virtual std::string GetIdentifier() const override { return "touchscreen"; }
  virtual std::string GetDisplayName() const override { return "Touchscreen"; }
  virtual bool IsScriptedInput() const override { return false; }

  void HandleTouchEvent(const SDL_Event& event);

protected:
  struct TouchButtonZone {
    e_ButtonFunction primary;
    e_ButtonFunction secondary;
  };

  TouchButtonZone MapZone(float x, float y) const;
  void ReleaseAll();

  bool buttonState[e_ButtonFunction_Size];
  bool prevButtonState[e_ButtonFunction_Size];
  Vector3 direction;

  bool stickActive;
  SDL_FingerID stickFingerId;
  float stickOriginX;
  float stickOriginY;
  float stickCurrentX;
  float stickCurrentY;

  std::map<SDL_FingerID, TouchButtonZone> activeButtonFingers;
  std::mutex stateMutex;
};

#endif
