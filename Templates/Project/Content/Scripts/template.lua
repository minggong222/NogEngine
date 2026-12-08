-- 새 프로젝트에서 Lua 생명주기 콜백과 액터 참조를 확인할 수 있는 템플릿입니다.

function BeginPlay()
    print("[BeginPlay] " .. Actor.UUID)
end

function Tick(DeltaTime)
end

function OnOverlap(Other)
end

function OnEndOverlap(Other)
end

function OnHit(Other, Hit)
end

function EndPlay()
    print("[EndPlay] " .. Actor.UUID)
end
