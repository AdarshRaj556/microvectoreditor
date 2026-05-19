The parser implemented in this directory is an LL(1) parser with the following
grammar:

***XML***
Document -> RootElem EOF
RootElem -> '<' SVG AttributeList '>' ElementList '</' SVG '>'
ElementList -> CONTENT ElementList | Element ElementList | epsilon
Element -> '<' GraphicObject
AttributeList -> Attribute AttributeList | epsilon
Attribute -> NAME '=' LITERAL

GraphicObject -> Rectangle | Circle | Line | Hexagon | Freehand | Text

***SHAPES (terminate wih '/>') *** 
Rectangle -> RECTANGLE AttributeList '/>'
Circle -> CIRCLE AttributeList '/>'
Line -> LINE AttributeList '/>'
Hexagon -> HEXAGON AttributeList '/>'
Freehand -> FREEHAND AttributeList '/>'

***TEXT (have content associated with them)***
Text -> TEXT AttributeList '>' CONTENT '</' TEXT '>'

Non-terminal are shown in UpperCamelCase and terminals are shown in ALLCAPS or
between 'single quotes'. The definition for terminals (tokens) may be found in
core/parser/token_defs.h
