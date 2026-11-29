# Expression checker formatter return ownership

Transferring the statement checker's recovered formatter to `Check(ASTExpr*)` and retaining the by-value checked result improves its selected original-offset complete instruction score from 788 to 1564 bytes (19262 original extent, 19298 candidate extent). Both historical snapshots reproduce identical records, including 1154 authenticated instruction relocations and the separately verified operator tables and Type names. Two dispatch instructions remain excluded.

This is regional evidence, not strict partial acceptance. The former checked-result-reference candidate remains preserved. The new source is `CheckASTExprFormatterReturnNov29.cpp`, with the existing specialized verifier's `formatter-return` source selector. No changes were made to the byte, literal, relocation or data verification rules.
