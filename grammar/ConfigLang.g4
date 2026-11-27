grammar ConfigLang;

program     : statement* EOF ;

statement   : constDecl
            | exprStmt
            ;

constDecl   : ID ASSIGN value SEMI ;

exprStmt    : EVAL expr EVAL SEMI ;

value       : NUMBER
            | STRING
            | array
            | dict
            | evalExpr
            ;

array       : LIST LPAREN (value (COMMA value)*)? RPAREN ;

dict        : LBRACE (pair (COMMA pair)*)? RBRACE ;

pair        : ID ARROW value ;

evalExpr    : PIPE evalItem+ PIPE ;

evalItem    : ID
            | NUMBER
            | PLUS
            | MINUS
            | STAR
            | MOD
            ;

LIST        : 'list' ;
REM         : 'REM' ~[\r\n]* -> skip ;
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
EVAL        : 'eval' ;

WS          : [ \t\r\n]+ -> skip ;