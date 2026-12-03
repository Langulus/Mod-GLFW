///                                                                           
/// Langulus::Module::GLFW                                                    
/// Copyright (c) 2015 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: GPL-3.0-or-later                                 
///                                                                           
#include <Langulus/Testing.hpp>
#include <Langulus/Allocator.hpp>
#include <Langulus/CppAPI/Platform.hpp>

using namespace Langulus;
using Things::Thing;


SCENARIO("Window creation") {
   static MemoryState memoryState;

   GIVEN("Init and shutdown cycles") {
      for (int repeat = 0; repeat != 10; ++repeat) {
         // Create root entity                                          
         auto root = Thing::Root<false>("GLFW");
         
         WHEN("The window is created via abstraction") {
            auto window = root.CreatePart<Things::Window>();

            // Update once                                              
            root.Update({});
            root.DumpHierarchy();

            REQUIRE(window.GetCount() == 1);
            REQUIRE(window.IsSparse());
            REQUIRE(window.CastsTo<Things::Window>());

            REQUIRE(root.GetParts().GetCount() == 1);
         }

      #if LANGULUS_FEATURE(MANAGED_REFLECTION)
         WHEN("The window is created via token") {
            auto window = root.CreatePartToken("Things::Window");

            // Update once                                              
            root.Update({});
            root.DumpHierarchy();

            REQUIRE(window.GetCount() == 1);
            REQUIRE(window.IsSparse());
            REQUIRE(window.CastsTo<Things::Window>());
            
            REQUIRE(root.GetParts().GetCount() == 1);
         }
      #endif

      }
      REQUIRE(memoryState.Assert());
      REQUIRE_FALSE(Allocator::CollectGarbage());
   }
}

