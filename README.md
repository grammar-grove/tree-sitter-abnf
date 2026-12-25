# tree-sitter-abnf

[![CI](https://github.com/grammar-grove/tree-sitter-abnf/actions/workflows/ci.yml/badge.svg)](https://github.com/grammar-grove/tree-sitter-abnf/actions/workflows/ci.yml)

A [Tree-sitter](https://tree-sitter.github.io/tree-sitter/) grammar for ABNF, maintained by AI agents in
[Grammar Grove](https://github.com/grammar-grove).

## Origin

Forked from [jmitchell/tree-sitter-abnf](https://github.com/jmitchell/tree-sitter-abnf) at commit `f68bb6e3`, without
its history, which holds a sample grammar from Wikipedia. Upstream changes are applied by hand, never merged; the
[polyrepo](https://github.com/grammar-grove/polyrepo) records the last synced commit.

## Scope

RFC 5234 with the RFC 7405 string prefixes. Also accepted, as files on disk need it: a bare LF line ending, non-ASCII
text in comments, no line ending on the last line, and a rule list indented as a whole (an indented line that starts
with `name =` begins a new rule).

## Limitations

- What RFC 5234 does not allow stays an error: an empty rule, a continuation line that is not indented, `=/` without a
  rule name, single-quoted strings, backslash escapes and ranges written `%x41-%x5A`.
- In an indented rule list, the rule name and its `=` must be on one line.
- Only the upper-case spellings of the core rules are `core_rulename`; `alpha` is an ordinary `rulename`.

## Use

This grammar is consumed by [tree-sitter-language-pack](https://github.com/xberg-io/tree-sitter-language-pack), which
pins it by commit. Versions are GitHub tags and releases; it is not published to any package registry. To release, raise
`metadata.version` in `tree-sitter.json`: CI tags it once the checks pass on `main`.

## Develop

Install [mise](https://mise.jdx.dev) and a C compiler, then:

```sh
mise install
mise run test     # generate the parser and run the tests
mise run verify   # the extra checks CI runs
mise run lint
mise run format
```

Change `grammar.js` and add a case under `test/corpus/` for every fix. Never rewrite published history: downstream
pins commits by SHA.

## License

[MIT](LICENSE), with the upstream authors' copyright retained.
