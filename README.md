# Micro-Vector Editor

This project presents a mini vector graphics editor based on SVG file format.
SVG files can be read, parsed and displayed wherein the objects contained can
be edited (resized/moved/style change). A rich editor supporting undo/redo and
cut/copy/paste actions is provided. Qt5 framework is used for rendering
graphics.

## Compiling

To compile the project, run

```sh
cmake -B build
cmake --build build
```

## Running

The compiled executable can be run by executing

```sh
./build/micro_vector_editor
```

## Architecture and Features

This project is structured into three major modules:
core/    -> Scanner + LL(1) SVG parser (refer core/parser/README_grammar.txt)
model/   -> Diagram, GraphicsObject heirarchy, Actions (Undo/Redo)
gui/     -> Main Window, Canvas, custom SelectionBox

The parser and model are independent of Qt (except that for rendering, each
object in model knows how to render itself). The parser is reasonably robust
in the sense that if it encounters an error during any point, it does not
throw an exception and instead returns the diagram parsed upto that point. It
can also handle arbitrary whitespace characters and make a decision on ignoring
versus keeping them (for example, in text, we would like to preserve
whitespace). The parser can also handle antagonistic inputs like "</svg>" in
the middle of the text correctly by escaping the input (converting '<' to
"&lt;" etc.).

The GUI supports disabling buttons and actions (such as undo and redo) when
no action can be taken.

