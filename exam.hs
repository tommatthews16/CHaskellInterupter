perfect :: Int -> Bool
perfect z = sum filter (\y -> mod z y == 0) [1..z - 1] == z

main :: IO ()
main = do
    putStrLn "Testing perfect 6..."
    print perfect 6
    putStrLn "Testing perfect 18..."
    print perfect 18
    putStrLn "Testing perfect 28..."
    print perfect 28
