generator :: [((Int, Int), (Int, Int), (Int, Int))]
generator = [((a, b), (c, d), (e, f)) | a <- [0..9], b <- [0..9], c <- [0..9], d <- [0..9], e <- [0..9], f <- [0..9]]

selector :: ((Int, Int), (Int, Int), (Int, Int)) -> Bool
selector ((a, b), (c, d), (e, f)) = a > b && b > c && c > d && d > e && e > f && a + b + c > 1 && a == 9

main :: IO ()
main = do
      print filter selector generator
