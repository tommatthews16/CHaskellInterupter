factorial :: Int -> Int
factorial 0 = 1
factorial n = n * factorial (n - 1)

main :: IO ()
main = do
     -- Calculate and print the factorial of 5
     let num = 10
     let result = factorial num
     putStrLn ("The factorial of " ++ (show num) ++ " is " ++ show result)
