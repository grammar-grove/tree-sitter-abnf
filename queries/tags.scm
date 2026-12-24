; Each rule of the rule list defines a grammar rule. An incremental alternative
; (`name =/ ...`) extends a rule defined elsewhere, so it is not a second definition: only the
; plain `=` token matches.

(rulelist
  (rule
    (rulename) @name
    (defined_as "=")) @definition.function)
