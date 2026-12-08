{\rtf1\ansi\ansicpg1252\cocoartf2870
\cocoatextscaling0\cocoaplatform0{\fonttbl\f0\fswiss\fcharset0 Helvetica;}
{\colortbl;\red255\green255\blue255;}
{\*\expandedcolortbl;;}
\margl1440\margr1440\vieww11520\viewh8400\viewkind0
\pard\tx720\tx1440\tx2160\tx2880\tx3600\tx4320\tx5040\tx5760\tx6480\tx7200\tx7920\tx8640\pardirnatural\partightenfactor0

\f0\fs24 \cf0 #pragma once\
#include <stdint.h>\
\
#if defined(SIM_NATIVE) && (SIM_NATIVE == 1)\
  #ifndef PROGMEM\
    #define PROGMEM\
  #endif\
#else\
  #include <pgmspace.h>\
#endif\
\
static constexpr int SPRITE_W = 48;\
static constexpr int SPRITE_H = 48;\
static constexpr int SPRITE_FRAMES = 4;\
static constexpr uint16_t CHROMA_KEY_565 = 0x07E0;\
\
// Placeholder 48x48 RGB565 (frame 0 = normal, frame 1 = blink, frame 2 = hop, frame 3 = sleep)\
static const uint16_t PLACEHOLDER_CAT[SPRITE_FRAMES][SPRITE_W * SPRITE_H] PROGMEM = \{\
  \{ 0x07E0 \},\
  \{ 0x07E0 \},\
  \{ 0x07E0 \},\
  \{ 0x07E0 \}\
\};}