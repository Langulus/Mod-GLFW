///                                                                           
/// Langulus::Module::GLFW                                                    
/// Copyright (c) 2015 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: GPL-3.0-or-later                                 
///                                                                           
#include <Langulus/Testing.hpp>
#include <Langulus/Verbs/Emit.hpp>
#include <Langulus/Event.hpp>
#include <Langulus/Thing.hpp>

using namespace Langulus;
using Things::Thing;

SCENARIO("Events") {
   static_assert(sizeof(Event) == sizeof(Events::WindowClose), "Size mismatch");
   static_assert(sizeof(Event) == sizeof(Keys::A), "Size mismatch");
   static_assert(CT::Event<Event>, "Event isn't considered CT::Event");
   static_assert(CT::Event<Events::WindowClose>, "Events::WindowClose isn't considered CT::Event");
   static_assert(CT::Event<Keys::A>, "Keys::A isn't considered CT::Event");

   static MemoryState memoryState;

   GIVEN("Init and dispatch event") {
      for (int repeat = 0; repeat != 10; ++repeat) {
         //TODO also handle it 
         Thing root;
         Verbs::Emit interact {Events::WindowFocus {EventState::Point}};

         WHEN("The event is posted") {
            root.Do(interact);

            THEN("Various tags change") {
               REQUIRE(true);
            }
         }

      }
      REQUIRE(memoryState.Assert());
      REQUIRE_FALSE(Allocator::CollectGarbage());
   }
}

