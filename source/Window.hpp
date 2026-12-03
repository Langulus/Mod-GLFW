///                                                                           
/// Langulus::Module::GLFW                                                    
/// Copyright (c) 2015 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: GPL-3.0-or-later                                 
///                                                                           
#pragma once
#include "Cursor.hpp"
#include <Langulus/Math/Gradient.hpp>
#include <Langulus/Math/Vector.hpp>
#include <Langulus/TPin.hpp>
#include <Langulus/Verbs/Associate.hpp>


namespace GLFW
{
   ///                                                                        
   ///   GLFW window                                                          
   ///                                                                        
   /// Encapsulates an OS window, relays create, move, select verbs to the    
   /// operating system, dispatches interact verbs to hierarchy upon user     
   /// input                                                                  
   struct Window final : Things::Window, ProducedFrom<GLFW::Platform> {
      using CTTI_Abstract  = No;
      using CTTI_Producer  = GLFW::Platform;
      using CTTI_Bases     = Things::Window;
      using CTTI_Ability   = Verbs::Associate;

   private:
      // The window handle (GLFW specific)                              
      GLFWwindow* mGLFWWindow = nullptr;
      // Window title                                                   
      Pin<Text, Tags::Name> mTitle = Text {"<untitled>"};
      // Window size, in pixels                                         
      Pin<Scale2, Tags::Size> mSize = Scale2 {640, 480};
      // Whether or not cursor is enabled                               
      Own<Cursor*, Tags::Cursor> mCursor;
      // Whether or not fullscreen is enabled on a specific monitor     
      Own<Monitor*, Tags::Monitor> mMonitor;
      // Native window handle, used by other modules, like Vulkan       
      Own<void*, Tags::NativeWindowHandle> mNativeWindowHandle;

      // Relative scrolling accumulator                                 
      Vec2 mScrollChange;
      // Mouse position, relative to window                             
      Own<Grad2v2, Tags::MousePosition> mMousePosition;
      // Mouse scroll                                                   
      Own<Grad2v2, Tags::MouseScroll> mMouseScroll;
      // Text input accumulator                                         
      Text mTextInput;
      // Clipboard                                                      
      Own<Text, Tags::Clipboard> mClipboard;

      using CTTI_Members = Members<
         &Window::mSize,
         &Window::mMousePosition,
         &Window::mMouseScroll,
         &Window::mTitle,
         &Window::mCursor,
         &Window::mMonitor,
         &Window::mNativeWindowHandle,
         &Window::mClipboard
      >;

   public:
       Window(GLFW::Platform const*, Neat const&);
      ~Window();

      void Associate(Verb&);
      void Refresh();

      bool IsClosed() const;
      bool IsInFocus() const;
      bool IsMouseOver() const;
      bool IsInteractable() const;

      auto GetNativeHandle() const noexcept -> void*;
      auto GetSize() const noexcept -> Scale2;
      bool IsMinimized() const noexcept;

      void Update();
      void SetSize(int, int);
      void PushTextInput(Text const&);
      void AccumulateScroll(Vec2 const&) noexcept;
   };
}