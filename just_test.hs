testFunc :: Int -> Int
testFunc x = 
    anotherFunc x
    where
        anotherFunc :: Int -> Int
        anotherFunc x = x + 1


main :: IO ()
main = testFunc 2
