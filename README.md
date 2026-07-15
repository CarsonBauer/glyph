# Glyph

*A Unix-style command-line interface for local AI models.*

Glyph is a lightweight CLI tool that connects to locally running large language models and brings AI capabilities directly into the terminal. Designed with the Unix philosophy in mind, Glyph behaves like any other command-line utility: it accepts input from arguments or standard input, processes it through a local AI model, and returns terminal-friendly output.

Unlike web-based chat interfaces, Glyph is built for developers, system administrators, and terminal users who want AI assistance integrated into their existing workflows.

## Features

* Query locally running AI models through Ollama
* Stream responses directly to the terminal
* Support standard Unix pipelines and shell scripting
* Generate terminal-friendly ASCII output and diagrams
* Interactive chat mode
* Configurable models and runtime settings
* No cloud dependency required

## Examples

```bash
glyph "Explain mutexes"
```

```bash
git diff | glyph review
```

```bash
tree src | glyph explain
```

```bash
journalctl -n 500 | glyph summarize
```

```bash
glyph --ascii "Draw a binary search tree"
```

## Philosophy

Glyph follows a simple principle:

> AI should feel like another Unix command.

Rather than replacing existing tools, Glyph is designed to work alongside them, fitting naturally into shell pipelines, scripts, and terminal-based workflows. The goal is to provide fast, local, and composable AI assistance without leaving the command line.

## Why "Glyph"?

A glyph is a visual symbol used to convey meaning. The name reflects the project's focus on presenting AI-generated information in a format that feels native to the terminal: concise text, structured output, and ASCII-based visualizations.

Whether answering questions, summarizing logs, reviewing code, or generating diagrams, Glyph transforms AI responses into symbols and structures that can be read, piped, and processed directly from the command line.

