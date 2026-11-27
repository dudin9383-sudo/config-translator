grammar ConfigLang;

program     : statement* EOF ;

statement   : constDecl
            | exprStmt
            ;

constDecl   : ID ASSIGN value SEMI ;

exprStmt    : evalExpr SEMI ;

value       : NUMBER
            | STRING
            | array
            | dict
            | evalExpr
            ;

array       : LIST LPAREN (value (COMMA value)*)? RPAREN ;

dict        : LBRACE (pair (COMMA pair)*)? RBRACE ;

pair        : ID ARROW value ;

evalExpr    : EVAL? PIPE evalBody PIPE ;

evalBody    : evalItem+ ;

evalItem    : ID
            | NUMBER
            | PLUS
            | MINUS
            | STAR
            | MOD
            ;

LIST        : 'list' ;
REM         : 'REM' ~[\r\n]* -> skip ;
EVAL        : 'eval' ;
ID          : [a-zA-Z][_a-zA-Z0-9]* ;
NUMBER      : [0-9]+ '.' [0-9]* ;
STRING      : '[[' (~']' | ']' ~']')* ']]' ;
ASSIGN      : '=' ;
ARROW       : '=>' ;
SEMI        : ';' ;
COMMA       : ',' ;
LPAREN      : '(' ;
RPAREN      : ')' ;
LBRACE      : '{' ;
RBRACE      : '}' ;
PIPE        : '|' ;
PLUS        : '+' ;
MINUS       : '-' ;
STAR        : '*' ;
MOD         : 'mod' ;

WS          : [ \t\r\n]+ -> skip ;