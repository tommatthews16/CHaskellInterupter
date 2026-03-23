generator :: [(Int, Int)]
generator = [(a, b) | a <- [0..2], b <- [0..2]]

selector :: [(Int, Int)] -> Bool
selector (a, b) = a /= 0 && a < b

main :: IO ()
main = do
    print filter selector generator
