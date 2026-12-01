import Base

# Run from the repo root: ./run_bend.sh XXXX YY [test]

def part_1(text: String) -> U32:
  0

def part_2(text: String) -> U32:
  0

def path_of(args: List<String>) -> String:
  match args:
    case Nil{}:
      "XXXX/dayYY/input.in"
    case Con{prog, rest}:
      match rest:
        case Nil{}:
          "XXXX/dayYY/input.in"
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

def report(+text: String) -> String:
  "Part 1: " ++ U32.show(part_1(text)) ++ "\nPart 2: " ++ U32.show(part_2(text))

def main() -> IO(Unit):
  do IO<Unit>:
    args : List<String> <- IO.args
    text : String <- read_file(path_of(args))
    IO.print(report(text))
