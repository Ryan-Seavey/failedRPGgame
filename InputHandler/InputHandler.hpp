#ifndef INPUTHANDLER_HPP
#define INPUTHANDLER_HPP

#include <SDL3/SDL.h>
#include <functional>
#include <utility>

#include "../Components/MoreComponents.hpp"

enum ProcTime : int{
   none = -1,
   pressed = 1 << 0,
   held = 1 << 1,
   released = 1 << 2,

   //indecies for the funny array of maps down below
   none_index = none,
   pressed_index,
   held_index,
   released_index,
};

inline int index_cast(ProcTime t) {
   switch (t) {
      case pressed: return pressed_index;
      case held: return held_index;
      case released: return released_index;
      default: return -1;
   }
}

inline std::vector<int> getIndecies(ProcTime t) {
   std::vector<int> v(3);
   if (t & ProcTime::pressed)  v.push_back(pressed_index);
   if (t & ProcTime::held)     v.push_back(held_index);
   if (t & ProcTime::released) v.push_back(released_index);
   return v;
}


struct Command {

   std::function<void()> command_;
   ProcTime procTime_;
   void execute() {
      command_();
   }

   Command(std::function<void()> comm, decltype(procTime_) type_ = pressed) : command_{std::move(comm)}, procTime_{type_} {}
   Command() = default;


};

enum Actions {
   pause_action,
   up_action,
   down_action,
   left_action,
   right_action,
   yes_action,
   no_action,
};


//It goes Key -> Action -> Command!
class InputHandler {
public:



   InputHandler() =delete;


   static void processInput();

   static bool isKeyPressed(SDL_Keycode key);
   static SDL_FPoint getMousePos();

   static void bindKeyToAction(SDL_Keycode, Actions);

   template <class... Commands>
   static void bindActionToCommand(Actions a, Commands&&... cmds) {
      (addCommand(a, std::forward<Commands>(cmds)), ...);
   }

   static SDL_Keycode string_to_SDLK(ryutil::str_cr);


   static const std::unordered_map<std::string, SDL_Keycode> keyMap;

private:
   static void addCommand(Actions a, const Command & c);

   static void handleKeyPress();
   static void handleKeyRelease();

   static inline std::unordered_map<SDL_Keycode, Actions> keyActionBindings_;
   static inline std::unordered_map<Actions, Command> actionPressedCommandBindings_;
   static inline std::unordered_map<Actions, Command> actionReleasedCommandBindings_;
};


#endif //INPUTHANDLER_HPP
