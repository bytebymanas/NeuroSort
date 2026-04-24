# Smart Sorting Studio — CLI Design Tokens

## Color Mapping (ANSI Terminal)
- PRIMARY   (#A2FF00)  → \033[92m  (Bright Green)
- SECONDARY (#00F5FF)  → \033[96m  (Bright Cyan)
- ERROR     (#FF7351)  → \033[91m  (Bright Red)
- SURFACE   (#0C0E0F)  → \033[90m  (Dark Gray)
- ON_SURFACE(#F6F6F7)  → \033[97m  (Bright White)
- OUTLINE   (#747577)  → \033[37m  (Gray)
- RESET                → \033[0m

## Typography
- Headlines : UPPERCASE, bold (\033[1m)
- Labels    : UPPERCASE, dim
- Body      : Normal weight
- Data      : Fixed-width alignment via setw

## Layout Rules
- No 1px borders → use ═══ heavy box-drawing for headers
- Section separation via blank lines (the "void")
- Sharp corners only (╔╗╚╝) — no rounded box-drawing
- Tables use │ vertical bars, ─ horizontal rules

## Components
- Table Header  : PRIMARY background text, bold
- Data Rows     : ON_SURFACE text, alternating SURFACE/dim
- Winner Row    : SECONDARY highlight
- Error States  : ERROR color
- Progress      : PRIMARY bar characters (█▓▒░)

## Micro-Interactions
- Sorting status: animated dots (. .. ...)
- Result reveal: line-by-line with 50ms delay
