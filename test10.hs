numbers :: Int -> Int -> Int
numbers a b = a * 10 + b

generator :: [((Int, Int), (Int, Int), (Int, Int))]
generator = [((a, b), (c, d), (e, f)) | a <- [0..9], b <- [0..9], c <- [0..9], d <- [0..9], e <- [0..9], f <- [0..9]]

selector :: ((Int, Int), (Int, Int), (Int, Int)) -> Bool
selector ((a, b), (c, d), (e, f)) = numbers a b > numbers c d && numbers c d > numbers e f && numbers a b + numbers c d + numbers e f < 50 && a == d && c == f

main :: IO ()
main = do
      print filter selector generator
--    print [((a, b), (c, d), (e, f)) | a <- [0..9], b <- [0..9], c <- [0..9], d <- [0..9], e <- [0..9], f <- [0..9], numbers a b > numbers c d, numbers c d > numbers e f]
--    print [(x, y, z) | x <- [1..80], y <- [1..20], z <- [2..60], x /= y, z > x, z == y, z /= 3, x + y < 60]
--    print [(s, t, q, u, v, w, x, y, z) | s <- [0..10], t <- [0..10], q <- [0..10], u <- [0..10], v <- [0..10], w <- [0..10], x <- [0..10], y <- [0..10], z <- [0..10], x /= y, z > x, z == y, z /= 3, x + y < 60, v < w, w < x, v + w + x + y + z < 16, q + u == 7, q < x + w, u <= w + x + y + z, s == t, s < u + y, t > y + z, s == w + y + z, w /= 1, v > 0]
