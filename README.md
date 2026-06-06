# Source To HTML Converter

**Developer:** Sai  **Language:** C99

## Architecture
```
Source File → Lexical Analyzer (FSM Parser) → Event Dispatcher → HTML Generator → HTML Output
```

## Build
```bash
make
```

## Usage
```bash
./src2html input.c                    # produces input.html
./src2html input.c output.html        # custom output name
./src2html input.c output.html theme.css   # custom CSS
```

## Modules
| File            | Responsibility                                    |
|-----------------|--------------------------------------------------|
| `parser.c/h`   | FSM-based lexer with 11 states                  |
| `events.c/h`   | Token dispatch pipeline                          |
| `html_writer.c/h` | HTML5 document generation with entity escaping |
| `source2html.c/h` | Orchestration: parser → events → writer        |
| `token_types.h` | Token enum and CSS class mapping                |
| `styles.css`    | Vim-inspired syntax highlighting theme           |
| `main.c`        | CLI entry point                                  |

## FSM States
`P_STATE_IDLE`, `P_STATE_SINGLE_LINE_COMMENT`, `P_STATE_MULTI_LINE_COMMENT`, `P_STATE_PREPROCESSOR_DIRECTIVE`, `P_STATE_STRING_LITERAL`, `P_STATE_IDENTIFIER`, `P_STATE_KEYWORD`, `P_STATE_HEADER_FILE`, `P_STATE_OPERATOR`, `P_STATE_NUMERIC_LITERAL`, `P_STATE_CHARACTER_LITERAL`

## Token Types
`TOKEN_TEXT`, `TOKEN_KEYWORD`, `TOKEN_IDENTIFIER`, `TOKEN_COMMENT`, `TOKEN_STRING`, `TOKEN_PREPROCESSOR`, `TOKEN_HEADER`, `TOKEN_NUMBER`, `TOKEN_OPERATOR`, `TOKEN_CHARACTER`, `TOKEN_EOF`

## License
MIT
