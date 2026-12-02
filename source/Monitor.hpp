///                                                                           
/// Langulus::Module::GLFW                                                    
/// Copyright (c) 2015 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: GPL-3.0-or-later                                 
///                                                                           
#pragma once
#include "Export.hpp"
#include <Langulus/Factory.hpp>


namespace GLFW
{
   ///                                                                        
   ///   GLFW monitor                                                         
   struct Monitor final : Things::Platform, ProducedFrom<GLFW::Platform> {
      using CTTI_Abstract  = No;
      using CTTI_Producer  = GLFW::Platform;
      using CTTI_Basese    = Things::Platform;

   public:
      Monitor(GLFW::Platform const*, Neat const&);

      void Refresh() final {}
   };
}