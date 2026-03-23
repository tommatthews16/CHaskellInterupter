-- Testing pattern matching in generators
--patternMatch = [(x,y) | Just x <- [Just 1, Nothing, Just 2], y <- [1..x]]
-- Should produce [(1,1),(2,1),(2,2)]

-- Complex test combining multiple features
-- complex1 = take 5 [(x,y,z) |
--     x <- [1..],
--     y <- [1..x],
--     z <- [y..x],
--     even (x + y + z)]
-- Should produce [(2,1,2),(3,2,2),(3,2,3),(3,3,3),(4,1,4)]

-- Test with string comprehensions
--stringComp = [c | str <- ["hello", "world"], c <- str, c `elem` ['a'..'m']]
-- Should produce "hell"

-- Main test function that runs all tests
main :: IO ()
main = do
--    putStrLn "Testing basic list comprehensions:"
--    print [x * 2 | x <- [1..5]] -- Should produce [2,4,6,8,10]
--    print [x | x <- [1..10], even x]  -- Should produce [2,4,6,8,10]
--
    putStrLn "Testing guards and multiple generators:"
    print [(x,y) | x <- [1..5], y <- [1..5], x < y, even (x + y)] -- Should produce [(1,3),(1,5),(2,4),(3,5)]
    
--    putStrLn "Testing nested comprehensions:"
--    print [[x + y | y <- [1..3]] | x <- [10,20,30]] -- Should produce [[11,12,13],[21,22,23],[31,32,33]]

--    putStrLn "Testing infinite lists (with take):"
--    print take 5 [x | x <- [1..10], even x]  -- Should produce [2,4,6,8,10]
--    print take 3 [(x,y) | x <- [1..10], y <- [1..x]] -- Should produce [(1,1),(2,1),(2,2)]
    
--    putStrLn "Testing pattern matching:"
--    print patternMatch
    
--    putStrLn "Testing complex comprehension:"
--    print complex1
    
--    putStrLn "Testing string comprehension:"
--    print stringComp
    
--    putStrLn "Testing let bindings:"
--    print [(x, y, sum) |
--            x <- [1..3],
--            y <- [1..x],
--            let sum = x + y,
--            sum < 5] -- Should produce [(1,1,2),(2,1,3),(2,2,4)]
