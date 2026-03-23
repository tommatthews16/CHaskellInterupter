generator :: [(Int, Int, Int)]
generator = [(a, b, c) | a <- [0..9], b <- [0..9], c <- [0..9]]

selector :: (Int, Int, Int) -> Bool
selector (a, b, c) = a > b && a + b > c && a /= 1

main :: IO ()
main = do
    print filter selector generator
