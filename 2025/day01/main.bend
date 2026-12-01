import Base

# Run from the repo root: bend 2025/day01/main.bend 2025/day01/input.in

type St is Data:
  St{pos: U32, c1: U32, c2: U32}

def sel(+b: Bool, +x: U32, +y: U32) -> U32:
  Bool.pick(U32, b, x, y)

# Applies one rotation (d is the char code of 'L' or 'R') and updates both counters.
def rotate(+d: U32, +n: U32, +pos: U32, +c1: U32, +c2: U32) -> St:
  # a left rotation is a right rotation on the mirrored dial
  +p = sel(U32.is_eq(d, 82), pos, U32.mod(U32.sub(100, pos), 100))
  +t = U32.add(p, n)
  +np = U32.mod(t, 100)
  +hits = U32.div(t, 100)
  +real = sel(U32.is_eq(d, 82), np, U32.mod(U32.sub(100, np), 100))
  St{real, U32.add(c1, sel(U32.is_zero(real), 1, 0)), U32.add(c2, hits)}

def flush(fire: Bool, +d: U32, +n: U32, s: St) -> St:
  match fire:
    case True{}:
      match s:
        case St{+pos, +c1, +c2}:
          rotate(d, n, pos, c1, c2)
    case False{}:
      s

def go(s: String, +d: U32, +n: U32, +has: Bool, st: St) -> St:
  match s:
    case SNil{}:
      flush(has, d, n, st)
    case SCon{h, t}:
      +c = Char.to_u32(h)
      +isnl = U32.is_eq(c, 10)
      +isdir = Bool.or(U32.is_eq(c, 76), U32.is_eq(c, 82))
      +isdig = Bool.and(U32.is_ge(c, 48), U32.is_le(c, 57))
      +n2 = sel(isdig, U32.add(U32.mul(n, 10), U32.sub(c, 48)), sel(Bool.or(isdir, isnl), 0, n))
      go(t, sel(isdir, c, d), n2, Bool.or(isdir, Bool.and(has, Bool.not(isnl))),
         flush(Bool.and(has, isnl), d, n, st))

def solve(s: String) -> St:
  go(s, 0, 0, False{}, St{50, 0, 0})

def report(s: St) -> String:
  match s:
    case St{+pos, +c1, +c2}:
      "Part 1: " ++ U32.show(c1) ++ "\nPart 2: " ++ U32.show(c2)

def path_of(args: List<String>) -> String:
  match args:
    case Nil{}:
      "input.in"
    case Con{prog, rest}:
      match rest:
        case Nil{}:
          "input.in"
        case Con{p, more}:
          p

def finish(r: File & Result<&1, &1, U32 & String, String>) -> IO(String):
  (f, res) = r
  match res:
    case Fail{e}:
      IO.die(String, 1, "cannot read input")
    case Done{text}:
      do IO<String>:
        File.close(f)
        return text

def read_file(path: String) -> IO(String):
  do IO<String>:
    f : File <- IO.try(File, File.open(path, "r"))
    r : File & Result<&1, &1, U32 & String, String> <- File.read(f, 1000000)
    finish(r)

def main() -> IO(Unit):
  do IO<Unit>:
    args : List<String> <- IO.args
    text : String <- read_file(path_of(args))
    IO.print(report(solve(text)))
