t :: Int -> Int
t x = let y = x in x

main :: IO ()
main = print(t 4)
